
#include <QCoreApplication>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QDebug>
#include <memory>

// Etat d'une connexion. Je le mets sur le tas (make_shared) pour qu'il survive
// d'un signal a l'autre : une variable locale du slot newConnection() serait morte.
struct Etat
{
    QByteArray tampon;        // octets recus mais pas encore traites (demi-ligne possible)
    int lignes = 0;           // nombre de lignes completes deja traitees
    qint64 octetsRecus = 0;   // total d'octets recus sur cette connexion
    quint16 portClient = 0;   // je le garde, car peerPort() ne vaut plus rien apres la fin
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QTcpServer serveur;

    // Je demande au noyau d'ouvrir le port 9001 sur 127.0.0.1.
    if (!serveur.listen(QHostAddress::LocalHost, 9001)) {
        qWarning() << "Je n'arrive pas a ecouter :" << serveur.errorString();
        return 1;
    }

    qInfo() << "J'ecoute sur" << serveur.serverAddress().toString()
            << "port" << serveur.serverPort();

    // Si EXIT_MS est positive, j'arrete mon programme apres ce delai.
    const int exitMs = qEnvironmentVariableIntValue("EXIT_MS");
    if (exitMs > 0) {
        QTimer::singleShot(exitMs, &app, &QCoreApplication::quit);
        qInfo() << "Je m'arreterai tout seul dans" << exitMs << "ms";
    }

    // Je branche newConnection() sur un slot qui vide la file d'attente.
    QObject::connect(&serveur, &QTcpServer::newConnection, &serveur, [&serveur]() {
        while (serveur.hasPendingConnections()) {
            QTcpSocket *socket = serveur.nextPendingConnection();

            // Chaque client a son propre etat, capture par valeur dans les lambdas.
            auto etat = std::make_shared<Etat>();
            etat->portClient = socket->peerPort();

            qInfo() << "Nouvelle connexion de" << socket->peerAddress().toString()
                    << "port distant" << socket->peerPort()
                    << "- mon port local" << socket->localPort();

            // Quand des octets arrivent, je les compte, je les ajoute a MON tampon,
            // puis je le decoupe : un readyRead() peut contenir plusieurs lignes
            // ou seulement une demi-ligne.
            QObject::connect(socket, &QTcpSocket::readyRead, socket, [socket, etat]() {
                const QByteArray recu = socket->readAll();
                etat->octetsRecus += recu.size();
                etat->tampon.append(recu);

                int pos;
                while ((pos = etat->tampon.indexOf('\n')) != -1) {
                    const QByteArray ligne = etat->tampon.left(pos);
                    etat->tampon.remove(0, pos + 1);   // je garde seulement ce qui suit le \n
                    etat->lignes++;

                    qInfo() << "Ligne" << etat->lignes << "recue :" << ligne;

                    // J'envoie l'acquittement applicatif "ack N\n".
                    socket->write("ack " + QByteArray::number(etat->lignes) + "\n");
                }
            });

            // J'affiche toutes les erreurs. La fin normale du client arrive ici aussi
            // (RemoteHostClosedError) : ce n'est pas une panne, je n'arrete donc rien.
            QObject::connect(socket, &QTcpSocket::errorOccurred, socket,
                             [socket](QAbstractSocket::SocketError) {
                                 qInfo() << "Signal d'erreur :" << socket->errorString();
                             });

            // disconnected() est le signal qui compte pour conclure la conversation :
            // j'affiche mon bilan, puis je libere le socket.
            QObject::connect(socket, &QTcpSocket::disconnected, socket, [socket, etat]() {
                qInfo() << "Client" << etat->portClient << "deconnecte. Bilan : octets recus ="
                        << etat->octetsRecus << ", lignes traitees =" << etat->lignes
                        << ", octets restes sans \\n =" << etat->tampon.size();
                socket->deleteLater();
            });
        }
    });

    qInfo() << "serveur demarre";
    return app.exec();
}