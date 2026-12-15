#include <QCoreApplication>
#include <QDebug>
#include <QThread>
#include <QMutex>

QMutex mesureMutex;
double temperature = 0.0;
double pression = 0.0;

class Sonde : public QThread {
protected:
    void run() override {
        for (int i = 0; i < 12; ++i) {
            mesureMutex.lock();
            temperature = 20.0 + i;
            pression = 1013.0 + i;
            QThread::msleep(300); // Mesure lente sous verrou
            mesureMutex.unlock();

            QThread::msleep(200);
        }
    }
};

// Le Releveur avec un lock() bloquant (Contre-exemple)
class Releveur : public QThread {
public:
    int releves = 0;

protected:
    void run() override {
        for (int i = 0; i < 50; ++i) {
            QThread::msleep(50);

            mesureMutex.lock(); // Bloque en attendant que la sonde libère le verrou
            double t = temperature;
            double p = pression;
            mesureMutex.unlock();

            releves++;
            qDebug() << "Relevé :" << t << "°C," << p << "hPa";
        }
    }
};

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    Sonde sonde;
    Releveur releveur;

    sonde.start();
    releveur.start();

    sonde.wait();
    releveur.wait();

    qInfo().noquote() << QStringLiteral("Total relevés bloquants : %1").arg(releveur.releves);

    return 0;
}