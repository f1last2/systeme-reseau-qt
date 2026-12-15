// ex3_semaphore : étape 1 (station de lavage) et étape 2 (pistolet de départ).

#include <QCoreApplication>
#include <QDebug>
#include <QMutex>
#include <QRandomGenerator>
#include <QSemaphore>
#include <QThread>
#include <QVector>

constexpr int NB_CLIENTS  = 8;
constexpr int NB_PLACES   = 3;
constexpr int NB_COUREURS = 6;

// ---------------------------------------------------------------------------



// Je crée 3 jetons
QSemaphore creneaux(NB_PLACES);

// Ces trois compteurs sont des DONNÉES partagées : je les protège avec un
// mutex dédié, distinct des jetons du sémaphore.
QMutex mutexOccupants;
int occupants    = 0;   // combien de clients sont sous les buses en ce moment
int maxOccupants = 0;   // le maximum que j'ai observé
int finis        = 0;   // combien de clients ont terminé leur lavage

class Client : public QThread
{
public:
    explicit Client(int id) : m_id(id) {}

protected:
    void run() override
    {
        // J'attends qu'un des 3 jetons soit disponible.
        creneaux.acquire();

        // J'entre : je mets à jour les compteurs et j'affiche sous le même verrou.
        mutexOccupants.lock();
        ++occupants;
        if (occupants > maxOccupants)
            maxOccupants = occupants;
        qInfo().noquote() << QStringLiteral("Client %1 entre : %2 sous les buses")
                                 .arg(m_id).arg(occupants);
        mutexOccupants.unlock();

        // Je me lave entre 600 et 1000 ms, sans tenir aucun mutex.
        QThread::msleep(QRandomGenerator::global()->bounded(600, 1001));

        // Je sors : je mets à jour les compteurs sous protection.
        mutexOccupants.lock();
        --occupants;
        ++finis;
        qInfo().noquote() << QStringLiteral("Client %1 sort : %2 sous les buses")
                                 .arg(m_id).arg(occupants);
        mutexOccupants.unlock();

        // Je rends mon badge pour qu'un autre client puisse entrer.
        creneaux.release();
    }

private:
    int m_id;
};

static void etape1StationDeLavage()
{
    qInfo() << "Étape 1 : station de lavage (8 clients, 3 places)";

    QVector<Client *> clients;
    for (int i = 1; i <= NB_CLIENTS; ++i)
        clients.append(new Client(i));

    // Je lance les 8 clients, puis j'attends qu'ils aient tous terminé.
    for (Client *c : std::as_const(clients))
        c->start();
    for (Client *c : std::as_const(clients))
        c->wait();

    // Tous les threads sont terminés : wait() me garantit la visibilité
    // de leurs écritures, je peux donc lire les compteurs.
    qInfo().noquote() << QStringLiteral("maxOccupants = %1 (attendu <= %2)")
                             .arg(maxOccupants).arg(NB_PLACES);
    qInfo().noquote() << QStringLiteral("finis = %1").arg(finis);

    qDeleteAll(clients);
}

// ---------------------------------------------------------------------------

// Je démarre à 0 jeton
QSemaphore departs(0);

class Coureur : public QThread
{
public:
    explicit Coureur(int id) : m_id(id) {}

protected:
    void run() override
    {
        qInfo().noquote() << QStringLiteral("Coureur %1 : sur la ligne, j'attends...")
        .arg(m_id);

        // Je m'endors ici : je ne repars qu'au coup de pistolet.
        departs.acquire();

        qInfo().noquote() << QStringLiteral("Coureur %1 : Parti !").arg(m_id);
    }

private:
    int m_id;
};

static void etape2PistoletDeDepart()
{
    qInfo() << "Étape 2 : pistolet de départ (6 coureurs)";

    QVector<Coureur *> coureurs;
    for (int i = 1; i <= NB_COUREURS; ++i)
        coureurs.append(new Coureur(i));

    for (Coureur *c : std::as_const(coureurs))
        c->start();

    // Je laisse 400 ms aux coureurs pour qu'ils s'endorment tous dans acquire().
    QThread::msleep(400);

    qInfo() << "PAF !";

    // Je libère les 6 jetons d'un seul appel.
    departs.release(NB_COUREURS);

    for (Coureur *c : std::as_const(coureurs))
        c->wait();

    qDeleteAll(coureurs);
}

// ---------------------------------------------------------------------------



int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    etape1StationDeLavage();
    etape2PistoletDeDepart();

    return (maxOccupants <= NB_PLACES && finis == NB_CLIENTS) ? 0 : 1;
}