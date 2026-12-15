// emetteur : envoie des datagrammes UDP vers le recepteur.
// Variables d'environnement : COUNT (defaut 1), SIZE (defaut : "ping N"),
// WAIT_MS (defaut 1000).
#include <QCoreApplication>
#include <QUdpSocket>
#include <QHostAddress>
#include <QByteArray>
#include <QTimer>
#include <QDebug>

static int lireEnv(const char *nom, int defaut)
{
    bool ok = false;
    const int v = qEnvironmentVariableIntValue(nom, &ok);
    return ok ? v : defaut;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const int count  = lireEnv("COUNT", 1);
    const int size   = lireEnv("SIZE", 0);
    const int waitMs = lireEnv("WAIT_MS", 1000);

    QUdpSocket socket;
    int pongs = 0;

    // Reponses : on affiche chaque ligne si peu de datagrammes, sinon on compte
    QObject::connect(&socket, &QUdpSocket::readyRead, [&]() {
        while (socket.hasPendingDatagrams()) {
            QByteArray donnees;
            donnees.resize(static_cast<int>(socket.pendingDatagramSize()));

            QHostAddress source;
            quint16 portSource = 0;

            const qint64 lus = socket.readDatagram(donnees.data(),
                                                   donnees.size(),
                                                   &source,
                                                   &portSource);
            if (lus < 0)
                continue;

            ++pongs;
            if (count <= 5)
                qInfo() << "recu" << lus << "octets :" << donnees.left(20)
                        << "de" << source.toString() << "port" << portSource;
        }
    });

    int acceptes = 0;
    int echecs = 0;

    for (int i = 1; i <= count; ++i) {
        const QByteArray contenu = (size > 0)
        ? QByteArray(size, 'x')
        : "ping " + QByteArray::number(i);

        const qint64 envoyes = socket.writeDatagram(contenu,
                                                    QHostAddress::LocalHost,
                                                    9001);
        if (envoyes < 0) {
            ++echecs;
            qCritical() << "echec de l'envoi" << i << ":" << socket.errorString();
        } else {
            ++acceptes;
            if (count <= 5)
                qInfo() << "octets confies au noyau :" << envoyes;
        }
    }

    qInfo() << "envois acceptes :" << acceptes << "/" << count
            << "- echecs :" << echecs;

    // Ecoute des reponses pendant WAIT_MS
    QTimer::singleShot(waitMs, &app, &QCoreApplication::quit);
    app.exec();

    qInfo() << "reponses recues :" << pongs;
    return echecs > 0 ? 1 : 0;
}