#include "workerthread.h"
#include <QDebug>

WorkerThread::WorkerThread(int limit, QObject *parent)
    : QThread(parent), m_limit(limit)
{
    // Question 2.1 : dans quel thread s'exécute le constructeur ?
    qInfo() << "Constructeur WorkerThread - thread():" << thread()
            << "currentThread():" << QThread::currentThread();
}

bool WorkerThread::isPrime(int n) const {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int d = 3; d * d <= n; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

void WorkerThread::run() {
    // Question 2.2 : dans quel thread s'exécute run() ?
    qInfo() << "run() - thread():" << thread()
            << "currentThread():" << QThread::currentThread();

    int primeCount = 0;

    // Calcul du pas pour 1% (optimisation exercice 3 pour éviter de saturer la file d'événements)
    int step = m_limit / 100;
    if (step < 1) step = 1;

    for (int n = 2; n <= m_limit; ++n) {
        // 1. On vérifie si l'utilisateur a cliqué sur Stop (demande d'interruption)
        if (isInterruptionRequested()) {
            qInfo() << "Calcul interrompu par l'utilisateur !";
            break; // On sort de la boucle proprement
        }

        if (isPrime(n)) {
            primeCount++;
        }

        // On émet la progression uniquement tous les 1% ou à la toute fin
        if (n % step == 0 || n == m_limit) {
            int percent = (int)(100LL * n / m_limit);
            emit progress(primeCount, percent);
        }
    }

    // 2. Une fois la boucle terminée ou interrompue, on émet le signal du résultat final
    emit resultReady(m_limit, primeCount);

    qInfo() << "Calcul terminé ! π(" << m_limit << ") =" << primeCount;
}