

#include <QCoreApplication>
#include <QDebug>
#include <QMutex>
#include <QMutexLocker>
#include <QThread>
#include <QVector>

constexpr int NB_THREADS    = 4;
constexpr int NB_INCREMENTS = 100'000;

int    compteur = 0;
QMutex mutexCompteur;   // un seul mutex, partagé par tous les ouvriers

// J'appelle incrementer() seulement quand je détiens déjà le mutex.
static void incrementer()
{
    const int copie = compteur;
    QThread::yieldCurrentThread();
    compteur = copie + 1;
}

// Je prends la garde, puis je peux sortir par deux chemins différents.
static bool incrementerSiDessous(int plafond)
{
    const QMutexLocker locker(&mutexCompteur);
    if (compteur >= plafond)
        return false;
    incrementer();
    return true;
}

class Ouvrier : public QThread
{
public:
    using QThread::QThread;

protected:
    void run() override
    {
        for (int i = 0; i < NB_INCREMENTS; ++i) {
            {
                // Je verrouille ici, au début du bloc.
                const QMutexLocker locker(&mutexCompteur);
                incrementer();
            }   // je déverrouille ici, à l'accolade fermante.

            // Ici, entre deux tours, je ne tiens plus le mutex :
            // les autres threads peuvent passer. Si je devais faire une
        }
    }
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // ----------------------------------------------------------------------------
    QVector<Ouvrier *> ouvriers;
    for (int i = 0; i < NB_THREADS; ++i)
        ouvriers.append(new Ouvrier);

    for (Ouvrier *o : std::as_const(ouvriers))
        o->start();
    for (Ouvrier *o : std::as_const(ouvriers))
        o->wait();

    const int attendu = NB_THREADS * NB_INCREMENTS;
    qInfo().noquote() << QStringLiteral("Étape 1 : obtenu = %1 attendu = %2 pertes = %3")
                             .arg(compteur).arg(attendu).arg(attendu - compteur);
    qDeleteAll(ouvriers);

    // je teste le return
    compteur = 5;

    const bool r1 = incrementerSiDessous(10);   // 5 < 10 : j'incrémente
    const bool r2 = incrementerSiDessous(3);    // 6 >= 3 : return anticipé
    qInfo().noquote() << QStringLiteral("Étape 2 : plafond 10 -> %1, plafond 3 -> %2, compteur = %3")
                             .arg(r1 ? "true" : "false")
                             .arg(r2 ? "true" : "false")
                             .arg(compteur);

    QThread *verif = QThread::create([] { incrementerSiDessous(100); });
    verif->start();
    const bool termine = verif->wait(2000);

    qInfo().noquote() << QStringLiteral("Étape 2 : mutex resté libre -> %1")
                             .arg(termine ? "OK, le programme se termine"
                                          : "ERREUR, verrou perdu");
    if (!termine)
        return 2;
    delete verif;

    // même résultat, mais la section critique
    qInfo() << "Étape 3 : la section critique est le bloc { ... } autour de incrementer().";

    return (compteur == 7 && attendu == 400000) ? 0 : 1;
}