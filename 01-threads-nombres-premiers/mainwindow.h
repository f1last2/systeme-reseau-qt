#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSpinBox>
#include <QPushButton>
#include <QProgressBar>
#include <QLabel>
#include <QTimer>
#include <QCloseEvent> // Ajouté pour que QCloseEvent soit reconnu

// Déclaration anticipée de la classe WorkerThread (évite les inclusions circulaires)
class WorkerThread;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override; // Déclaration de la surcharge de fermeture

private slots:
    void onStartClicked();
    void updateHeartbeat(); // Pour le QTimer du heartbeat
    void onProgress(int primesSoFar, int percent);
    void onResultReady(int limit, int primeCount);
    void onThreadFinished();

private:
    Ui::MainWindow *ui;

    bool isPrime(int n) const;

    QSpinBox *m_limitSpin;
    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QProgressBar *m_progressBar;
    QLabel *m_resultLabel;
    QLabel *m_heartbeatLabel;
    QTimer *m_heartbeatTimer;
    WorkerThread *m_worker = nullptr; // Pointeur vers le worker en cours
};

#endif // MAINWINDOW_H