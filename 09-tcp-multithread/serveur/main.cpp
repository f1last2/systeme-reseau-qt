// Serveur TCP - etat final du premier TP TCP (mono-thread), point de depart
// du deuxieme.
//
// Convention du service (identique au premier TP TCP) :
//   - chaque message recu se termine par un octet '\n' et n'en contient pas d'autre ;
//   - pour chaque ligne complete recue, le serveur repond "ack N taille\n",
//     ou N est le numero de la ligne sur cette connexion et taille sa longueur en octets.
//
// Variables d'environnement :
//   PORT     : port d'ecoute                      (defaut 9001)
//   EXIT_MS  : arret automatique apres ce delai   (defaut : jamais)
//   SLOW_MS  : temps de traitement simule par ligne, en ms (defaut 0)
//
// Ce serveur est entierement pilote par la boucle d'evenements de Qt :
// il n'execute jamais de attente bloquante, il repond aux signaux.
// Le deuxieme TP TCP part d'ici.

#include <QCoreApplication>
#include <QTcpServer>
#include <QTcpSocket>
#include <QThread>
#include <QMutex>
#include <QMutexLocker>
#include <QElapsedTimer>
#include <QList>
#include <QDebug>

// État partagé : un seul exemplaire, atteint par référence depuis chaque worker.
struct EtatServeur {
    qint64 lignes = 0;      // compteur global de lignes
    qint64 octets = 0;      // compteur global d'octets
    int slowMs = 0;
    bool lock = false;      // LOCK=1 : compteurs protégés par le mutex
    QElapsedTimer chrono;
    QMutex mutex;           // protège lignes et octets
};

class ClientWorker : public QThread {
public:
    ClientWorker(qintptr descripteur, EtatServeur &etat)
        : m_descripteur(descripteur), m_etat(etat) {}

protected:
    void run() override
    {
        // La socket est créée ICI, dans le thread du worker.
        QTcpSocket socket;
        if (!socket.setSocketDescriptor(m_descripteur)) {
            qWarning() << "setSocketDescriptor :" << socket.errorString();
            return;
        }
        const quintptr idThread = quintptr(QThread::currentThreadId());
        qInfo() << "[thread" << idThread << "] connexion de"
                << socket.peerAddress().toString() << "port" << socket.peerPort();

        // Tampon et compteurs de CETTE connexion : locaux, un seul thread y touche.
        QByteArray tampon;
        qint64 lignes = 0, octets = 0;

        auto traiter = [&]() {
            qsizetype fin;
            while ((fin = tampon.indexOf('\n')) >= 0) {
                const QByteArray ligne = tampon.left(fin);
                tampon.remove(0, fin + 1);
                const qint64 taille = ligne.size() + 1;
                ++lignes;
                octets += taille;

                if (m_etat.slowMs > 0)
                    QThread::msleep(ulong(m_etat.slowMs));

                // Mise à jour des compteurs GLOBAUX
                if (m_etat.lock) {
                    // Mode protégé : la zone verrouillée couvre les DEUX compteurs.
                    QMutexLocker verrou(&m_etat.mutex);
                    ++m_etat.lignes;
                    m_etat.octets += taille;
                } else {
                    // Mode non protégé : forme étalée, la fenêtre entre
                    // lecture et écriture est élargie par msleep(0).
                    const qint64 lignesLues = m_etat.lignes;
                    const qint64 octetsLus = m_etat.octets;
                    QThread::msleep(0);
                    m_etat.lignes = lignesLues + 1;
                    m_etat.octets = octetsLus + taille;
                }

                socket.write("ack " + QByteArray::number(lignes) + " "
                             + QByteArray::number(ligne.size()) + "\n");

                if (lignes <= 3 || lignes % 500 == 0)
                    qInfo() << "[thread" << idThread << "] ligne" << lignes
                            << "de" << ligne.size() << "octets |"
                            << QString::fromUtf8(ligne.left(20));
            }
            socket.waitForBytesWritten(2000);
        };

        while (socket.state() == QAbstractSocket::ConnectedState) {
            if (!socket.waitForReadyRead(500)) {
                if (socket.state() != QAbstractSocket::ConnectedState)
                    break;      // le client est parti
                continue;       // simple expiration
            }
            tampon.append(socket.readAll());
            traiter();
        }

        qInfo() << "[thread" << idThread << "] deconnexion | octets recus" << octets
                << "| lignes" << lignes
                << "| reste dans le tampon" << tampon.size();

        if (socket.state() != QAbstractSocket::UnconnectedState) {
            socket.disconnectFromHost();
            if (socket.state() != QAbstractSocket::UnconnectedState)
                socket.waitForDisconnected(2000);
        }
    }

private:
    qintptr m_descripteur;
    EtatServeur &m_etat;
};

class ThreadedServer : public QTcpServer {
public:
    explicit ThreadedServer(EtatServeur &etat, QObject *parent = nullptr)
        : QTcpServer(parent), m_etat(etat) {}

    // Détruit les workers terminés.
    void nettoyer()
    {
        for (auto it = workers.begin(); it != workers.end();) {
            if ((*it)->isFinished()) {
                delete *it;
                it = workers.erase(it);
            } else {
                ++it;
            }
        }
    }

    QList<ClientWorker *> workers;

protected:
    void incomingConnection(qintptr descripteur) override
    {
        auto *worker = new ClientWorker(descripteur, m_etat);
        workers.append(worker);
        worker->start();
    }

private:
    EtatServeur &m_etat;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    const int port = qEnvironmentVariableIntValue("PORT") > 0
                         ? qEnvironmentVariableIntValue("PORT") : 9001;
    const int exitMs = qEnvironmentVariableIntValue("EXIT_MS");

    EtatServeur etat;
    etat.slowMs = qEnvironmentVariableIntValue("SLOW_MS");
    etat.lock = qEnvironmentVariableIntValue("LOCK") != 0;

    ThreadedServer serveur(etat);
    if (!serveur.listen(QHostAddress::LocalHost, quint16(port))) {
        qCritical() << "listen impossible sur le port" << port << ":"
                    << serveur.errorString();
        return 1;
    }
    qInfo() << "serveur a l'ecoute sur" << port << "| LOCK =" << etat.lock;

    etat.chrono.start();

    while (true) {
        if (exitMs > 0 && etat.chrono.elapsed() >= exitMs)
            break;                                   // échéance EXIT_MS

        serveur.nettoyer();

        bool expire = false;
        serveur.waitForNewConnection(200, &expire);
    }

    serveur.nettoyer();
    qInfo() << "bilan global | lignes" << etat.lignes << "| octets" << etat.octets
            << "| duree" << etat.chrono.elapsed() << "ms";
    return 0;
}