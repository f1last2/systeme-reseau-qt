#ifndef WORKERTHREAD_H
#define WORKERTHREAD_H

#include <QThread>

class WorkerThread : public QThread
{
    Q_OBJECT
public:
    //  je fixe N  AVANT start() ; le worker ne le change jamais ensuite.
    explicit WorkerThread(int limit, QObject *parent = nullptr);

protected:
    void run() override; // Exécuté dans le NOUVEAU thread, une seule fois

signals:
    // declaration
    void progress(int primesSoFar, int percent);
    void resultReady(int limit, int primeCount);

private:
    int m_limit;
    bool isPrime(int n) const; // mon helper de division successive
};

#endif // WORKERTHREAD_H