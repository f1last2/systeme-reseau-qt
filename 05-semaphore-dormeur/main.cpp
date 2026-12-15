// ex3_dormeur : un thread parqué dans acquire() ne voit jamais le drapeau.

#include <QCoreApplication>
#include <QDebug>
#include <QSemaphore>
#include <QThread>

#include <atomic>

// Je ne relâche jamais ce sémaphore : le dormeur reste parqué dedans.
QSemaphore jamaisRelache(0);

// Le drapeau est atomique pour éviter toute course de données.
// Le problème ici n'est pas la visibilité, c'est que personne ne le relit.
std::atomic<bool> arrete{false};

class Dormeur : public QThread
{
protected:
    void run() override
    {
        qInfo() << "Dormeur : je démarre.";

        while (!arrete.load()) {
            // Je me parque ici : tant que je suis dans acquire(), je ne
            // reviens jamais tester le drapeau.
            jamaisRelache.acquire();
        }

        qInfo() << "Dormeur : j'ai vu le drapeau, je m'arrête.";
    }
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    Dormeur dormeur;
    dormeur.start();

    // Je laisse au dormeur le temps de s'endormir dans acquire().
    QThread::msleep(300);

    qInfo() << "Main : je lève le drapeau arrete.";
    arrete.store(true);

    // J'attends 1 seconde que le dormeur s'arrête.
    const bool termine = dormeur.wait(1000);

    if (termine) {
        qInfo() << "Main : le dormeur s'est arrêté (résultat inattendu).";
        return 0;
    }

    qInfo() << "Main : ECHEC, le dormeur n'a jamais vu le drapeau (il dort dans acquire()).";

    // Pour que le programme se termine, je réveille le dormeur avec un jeton :
    // il sort d'acquire(), relit le drapeau (déjà levé) et s'arrête.
    qInfo() << "Main : je le réveille avec release() pour pouvoir quitter.";
    jamaisRelache.release();
    dormeur.wait();
    qInfo() << "Main : le dormeur est terminé.";

    return 1;   // code 1 = le drapeau seul était inopérant
}