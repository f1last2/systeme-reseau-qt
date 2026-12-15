
#include <QCoreApplication>
#include <QTcpSocket>
#include <QTimer>
#include <QDebug>
#include <memory>

// Mon etat de reception : meme principe que cote serveur.
struct Etat
{
    QByteArray tampon;   // octets recus pas encore decoupes en lignes
    int acquittes = 0;   // nombre d'accuses "ack N" recus
};

// Je lis une variable d'environnement entiere. Si elle est absente, je prends la valeur par defaut.
static int lireEnv(const char *nom, int defaut)
{
    bool ok = false;
    const int v = qEnvironmentVariableIntValue(nom, &ok);
    return ok ? v : defaut;
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    QTcpSocket socket;

    // Je demande la connexion, puis j'attends que la poignee de main aboutisse.
    socket.connectToHost(QHostAddress::LocalHost, 9001);
    if (!socket.waitForConnected(3000)) {
        qWarning() << "Je n'arrive pas a me connecter :" << socket.errorString();
        return 1;
    }

    qInfo() << "Je suis connecte. Mon port local :" << socket.localPort()
            << "- serveur :" << socket.peerAddress().toString() << socket.peerPort();

    // Je lis COUNT (3 par defaut) et WAIT_MS (1000 par defaut).
    const int count  = lireEnv("COUNT", 3);
    const int waitMs = lireEnv("WAIT_MS", 1000);

    // Les accuses reviennent en asynchrone : j'ajoute ce que je recois a mon tampon,
    // puis je le decoupe ligne par ligne et je compte les accuses.
    auto etat = std::make_shared<Etat>();
    QObject::connect(&socket, &QTcpSocket::readyRead, &socket, [&socket, etat]() {
        etat->tampon.append(socket.readAll());

        int pos;
        while ((pos = etat->tampon.indexOf('\n')) != -1) {
            const QByteArray ligne = etat->tampon.left(pos);
            etat->tampon.remove(0, pos + 1);
            etat->acquittes++;
            qInfo() << "J'ai recu :" << ligne;
        }
    });

    // J'ecris mes messages "ping 1\n", "ping 2\n"... sans rien attendre entre deux write().
    for (int i = 1; i <= count; ++i)
        socket.write("ping " + QByteArray::number(i) + "\n");

    // J'attends que le tampon d'emission parte vraiment.
    socket.waitForBytesWritten(3000);
    qInfo() << "J'ai ecrit" << count << "messages";

    // Je rends la main a la boucle d'evenements pendant waitMs pour recevoir les accuses,
    // puis j'affiche mon bilan, je ferme proprement et je quitte.
    QTimer::singleShot(waitMs, &app, [&app, &socket, etat, count]() {
        qInfo() << "Bilan : messages ecrits =" << count
                << ", acquittes recus =" << etat->acquittes;

        socket.disconnectFromHost();
        if (socket.state() != QAbstractSocket::UnconnectedState)
            socket.waitForDisconnected(3000);
        qInfo() << "Etat final du socket :" << socket.state();
        app.quit();
    });

    return app.exec();
}