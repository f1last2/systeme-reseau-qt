// Client de charge du deuxieme TP TCP. NE PAS MODIFIER PENDANT LE TP : c'est l'outil
// qui permet de presenter plusieurs clients a la fois au serveur.
//
// Variables d'environnement :
//   PORT     : port du serveur                    (defaut 9001)
//   CLIENTS  : nombre de connexions simultanees   (defaut 1)
//   COUNT    : messages envoyes PAR connexion     (defaut 2)
//   SIZE     : si positif, chaque message vaut SIZE octets 'x' ; sinon "ping N"
//   WAIT_MS  : temps d'ecoute apres les ecritures (defaut 1000)
//   CLOSE_ON_DONE : 1 = chaque connexion se ferme des que TOUS ses accusés
//                   sont recus. Utile avec un serveur sequentiel : sans
//                   cela, la connexion reste ouverte jusqu'au WAIT_MS et
//                   bloque le client suivant.
//
// Les CLIENTS connexions sont ouvertes dans la MEME boucle d'evenements :
// un seul processus, un seul thread, plusieurs sockets.

#include <QCoreApplication>
#include <QTcpSocket>
#include <QTimer>
#include <QElapsedTimer>
#include <QDebug>
#include <QVector>

struct Connexion {
    int numero = 0;
    QTcpSocket *socket = nullptr;
    QByteArray tampon;
    qint64 accus = 0;
    qint64 octetsConfies = 0;
    qint64 msDernierAccuse = -1;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    int clients = qEnvironmentVariableIntValue("CLIENTS");
    if (clients <= 0)
        clients = 1;
    int count = qEnvironmentVariableIntValue("COUNT");
    if (count <= 0)
        count = 2;
    const int size = qEnvironmentVariableIntValue("SIZE");
    const int port = qEnvironmentVariableIntValue("PORT") > 0
                         ? qEnvironmentVariableIntValue("PORT") : 9001;
    int waitMs = qEnvironmentVariableIntValue("WAIT_MS");
    if (waitMs <= 0)
        waitMs = 1000;
    const bool closeOnDone = qEnvironmentVariableIntValue("CLOSE_ON_DONE") != 0;

    QVector<Connexion *> liste;
    QElapsedTimer chrono;

    // Ouverture de toutes les connexions, puis ecriture de tous les lots.
    // A la sortie de cette boucle, le serveur a donec sous les yeux
    // `clients` connexions actives, chacune avec ses `count` messages.
    for (int c = 0; c < clients; ++c) {
        auto *cx = new Connexion;
        cx->numero = c + 1;
        cx->socket = new QTcpSocket;

        QObject::connect(cx->socket, &QTcpSocket::readyRead, cx->socket,
                         [cx, &chrono, count, closeOnDone]() {
            cx->tampon.append(cx->socket->readAll());
            qsizetype fin;
            while ((fin = cx->tampon.indexOf('\n')) >= 0) {
                cx->tampon.remove(0, fin + 1);
                ++cx->accus;
                cx->msDernierAccuse = chrono.elapsed();
                if (cx->accus <= 3 || cx->accus % 500 == 0)
                    qInfo() << "[client" << cx->numero << "] accuse" << cx->accus;
                // CLOSE_ON_DONE : la conversation est finie, on la ferme
                // tout de suite au lieu d'attendre le WAIT_MS.
                if (closeOnDone && cx->accus >= count &&
                    cx->socket->state() == QAbstractSocket::ConnectedState) {
                    cx->socket->disconnectFromHost();
                    qInfo() << "[client" << cx->numero << "] tous ses accuses recus, fermeture";
                }
            }
        });

        QObject::connect(cx->socket, &QTcpSocket::errorOccurred, cx->socket,
                         [cx](QAbstractSocket::SocketError) {
            qInfo() << "[client" << cx->numero << "] signal d'erreur :"
                    << cx->socket->errorString();
        });
        QObject::connect(cx->socket, &QTcpSocket::disconnected, cx->socket,
                         [cx]() {
            qInfo() << "[client" << cx->numero << "] deconnecte par le pair";
        });

        cx->socket->connectToHost(QHostAddress::LocalHost, quint16(port));
        if (!cx->socket->waitForConnected(3000)) {
            qCritical() << "[client" << cx->numero << "] connexion impossible :"
                        << cx->socket->errorString();
            return 1;
        }

        for (int numero = 1; numero <= count; ++numero) {
            QByteArray message;
            if (size > 0)
                message = QByteArray(size, 'x');
            else
                message = QByteArray("ping ") + QByteArray::number(cx->numero)
                          + "-" + QByteArray::number(numero);
            message.append('\n');
            const qint64 acceptes = cx->socket->write(message);
            if (acceptes < 0) {
                qCritical() << "[client" << cx->numero << "] ecriture refusee";
                return 1;
            }
            cx->octetsConfies += acceptes;
        }
        liste.append(cx);
        qInfo() << "[client" << cx->numero << "] connecte, port"
                << cx->socket->localPort() << "|" << count << "messages ecrits";
    }
    chrono.start();

    // Fermeture et bilan global apres WAIT_MS d'ecoute.
    QTimer::singleShot(waitMs, &app, [&liste, &app, count, &chrono]() {
        qint64 accuseTotal = 0, confiesTotal = 0, dernier = -1, attendu = 0;
        for (Connexion *cx : liste) {
            accuseTotal += cx->accus;
            confiesTotal += cx->octetsConfies;
            attendu += count;
            dernier = qMax(dernier, cx->msDernierAccuse);
        }
        qInfo() << "bilan | connexions" << liste.size()
                << "| messages attendus" << attendu
                << "| accuses recus" << accuseTotal
                << "| octets confies" << confiesTotal
                << "| temps du dernier accuse" << dernier << "ms"
                << "| ecoule" << chrono.elapsed() << "ms";

        for (Connexion *cx : liste) {
            cx->socket->disconnectFromHost();
            if (cx->socket->state() != QAbstractSocket::UnconnectedState)
                cx->socket->waitForDisconnected(2000);
        }
        app.quit();
    });

    return app.exec();
}
