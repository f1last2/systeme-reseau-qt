#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Code de l'exercice 2 : Connexion du bouton et logique de conversion
    connect(ui->btnConvertir, &QPushButton::clicked, this, [this]() {
        bool ok = false;
        int celsius = ui->edtCelsius->text().trimmed().toInt(&ok);

        // Gestion d'erreur si la saisie n'est pas un nombre
        if (!ok) {
            ui->lblFahrenheit->setText("Saisie invalide.");
            return;
        }

        // Calcul de la température en Fahrenheit (F = C * 9/5 + 32)
        double fahrenheit = celsius * 9.0 / 5.0 + 32.0;

        // Affichage formaté (1 chiffre après la virgule)
        ui->lblFahrenheit->setText("Celsius : " + QString::number(celsius)
                                   + " --> Fahrenheit : "
                                   + QString::number(fahrenheit, 'f', 1));
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}
