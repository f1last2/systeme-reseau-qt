// recepteur : recoit les datagrammes UDP destines au port 9001.
#include <QCoreApplication>
#include <QUdpSocket>
#include <QHostAddress>
#include <QByteArray>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QUdpSocket socket;

    if (!socket.bind(QHostAddress::LocalHost, 9001)) {
        qCritical() << "echec du bind :" << socket.errorString();
        return 1;
    }
    qInfo() << "ecoute sur 127.0.0.1:9001";

    QObject::connect(&socket, &QUdpSocket::readyRead, [&socket]() {
        while (socket.hasPendingDatagrams()) {
            QByteArray donnees;
            donnees.resize(static_cast<int>(socket.pendingDatagramSize()));

            QHostAddress expediteur;
            quint16 portExpediteur = 0;

            const qint64 lus = socket.readDatagram(donnees.data(),
                                                   donnees.size(),
                                                   &expediteur,
                                                   &portExpediteur);
            if (lus < 0)
                continue;

            qInfo() << "recu" << lus << "octets :" << donnees
                    << "de" << expediteur.toString() << "port" << portExpediteur;

            // Exercice 3 : repondre a l'expediteur de CE datagramme
            socket.writeDatagram(QByteArray("pong"), expediteur, portExpediteur);
        }
    });

    return app.exec();
}