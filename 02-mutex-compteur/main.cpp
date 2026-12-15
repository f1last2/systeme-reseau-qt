#include <QCoreApplication>
#include <QDebug>
#include <QThread>
#include <QVector>
#include <QMutex>

constexpr int NB_THREADS = 4;
constexpr int NB_INCREMENTS = 100'000;
int compteur = 0;

// Supprime ou commente le mutex global ici :
// QMutex mutexCompteur;

static void incrementer()
{
    const int copie = compteur;
    QThread::yieldCurrentThread();
    compteur = copie + 1;
}

class Ouvrier : public QThread
{
public:
    using QThread::QThread;

private:
    QMutex m_mutexLocal; // 1. Déclarer un mutex MEMBRE (propre à chaque ouvrier)

protected:
    void run() override
    {
        for (int i = 0; i < NB_INCREMENTS; ++i) {
            m_mutexLocal.lock();   // 2. Verrouiller SON PROPRE mutex
            incrementer();
            m_mutexLocal.unlock(); // 3. Déverrouiller SON PROPRE mutex
        }
    }
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QVector<Ouvrier *> ouvriers;
    for (int i = 0; i < NB_THREADS; ++i)
        ouvriers.append(new Ouvrier);

    for (Ouvrier *o : std::as_const(ouvriers))
        o->start();
    for (Ouvrier *o : std::as_const(ouvriers))
        o->wait();

    const int attendu = NB_THREADS * NB_INCREMENTS;
    qInfo().noquote() << QStringLiteral("obtenu = %1 attendu = %2 pertes = %3")
                             .arg(compteur).arg(attendu).arg(attendu - compteur);

    qDeleteAll(ouvriers);
    return compteur == attendu ? 0 : 1;
}