#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "workerthread.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ici je fais la liaison avec les pointeurs du fichier UI
    m_limitSpin      = ui->m_limitSpin;
    m_startButton    = ui->m_startButton;
    m_stopButton     = ui->m_stopButton;
    m_progressBar    = ui->m_progressBar;
    m_resultLabel    = ui->m_resultLabel;
    m_heartbeatLabel = ui->m_heartbeatLabel;

    // je fais la connexion du bouton start ici
    connect(m_startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);

    // je fais la connexion du bouton Stop ici
    connect(m_stopButton, &QPushButton::clicked, this, [this]() {
        if (m_worker != nullptr) {
            m_worker->requestInterruption();
        }
    });

    // CONFIGURATION
    m_heartbeatTimer = new QTimer(this);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &MainWindow::updateHeartbeat);
    m_heartbeatTimer->start(100);
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::isPrime(int n) const {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int d = 3; d * d <= n; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

void MainWindow::onStartClicked() {
    // Si un calcul est déjà en cours, on évite d'en lancer un deuxième
    if (m_worker != nullptr) return;

    // je desactive le bouton start pendant l'execution
    m_startButton->setEnabled(false);

    m_progressBar->setValue(0);
    m_resultLabel->clear();

    // On assigne le worker à notre variable membre m_worker
    m_worker = new WorkerThread(m_limitSpin->value(), this);

    // je fais la connexion aux slots dédiés de la classe
    connect(m_worker, &WorkerThread::progress, this, &MainWindow::onProgress);
    connect(m_worker, &WorkerThread::resultReady, this, &MainWindow::onResultReady);

    // Connexions demandées à l'exercice 4 pour la fin propre du thread
    connect(m_worker, &WorkerThread::finished, m_worker, &QObject::deleteLater);
    connect(m_worker, &WorkerThread::finished, this, &MainWindow::onThreadFinished);

    m_worker->start();
}

// j'implémente le slot de progression
void MainWindow::onProgress(int primesSoFar, int percent) {
    Q_UNUSED(primesSoFar);
    m_progressBar->setValue(percent);
}

// ici je mets la fonction du slot de résultat
void MainWindow::onResultReady(int limit, int primeCount) {
    m_resultLabel->setText(QString("π(%1) = %2").arg(limit).arg(primeCount));
}

// Slot explicite pour la fin du thread (Exercice 4, Étape 1 & 2)
void MainWindow::onThreadFinished() {
    m_startButton->setEnabled(true); // Réactive le bouton Start
    m_worker = nullptr;               // Remet le pointeur membre à nullptr
}

void MainWindow::updateHeartbeat() {
    static bool state = false;
    m_heartbeatLabel->setText(state ? "o" : " ");
    state = !state;
}

void MainWindow::closeEvent(QCloseEvent *event) {
    // Si un calcul est en cours lors de la fermeture de la fenêtre
    if (m_worker != nullptr) {
        m_worker->requestInterruption(); // Demande l'arrêt
        m_worker->wait();                  // Bloque le thread GUI le temps que run() s'arrête proprement
    }
    event->accept(); // Laisse la fenêtre se fermer
}