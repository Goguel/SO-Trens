#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

   // Garante que os valores dos sliders sejam 100
    // (Isso corrige o bug do "iniciar parado")
    ui->horizontalSlider_1->setValue(100);
    ui->horizontalSlider_2->setValue(100);

    // Define as cores
    ui->label_trem1->setStyleSheet("QLabel { background: green; color: white; }");
    ui->label_trem2->setStyleSheet("QLabel { background: red; color: white; }");
    ui->horizontalSlider_1->setStyleSheet("QSlider::groove:horizontal { background: green; }");
    ui->horizontalSlider_2->setStyleSheet("QSlider::groove:horizontal { background: red; }");
    
    mutex = new QMutex();

    //Cria o trem com seu (ID, posição X, posição Y)
    trem1 = new Trem(1,60,30, mutex);
    trem2 = new Trem(2,340,30, mutex);

    trem1->setVelocidade(100);
    trem2->setVelocidade(80);

    trem1->setVelocidade(ui->horizontalSlider_1->value());
    trem2->setVelocidade(ui->horizontalSlider_2->value());

    /*
     * Conecta o sinal UPDATEGUI à função UPDATEINTERFACE.
     * Ou seja, sempre que o sinal UPDATEGUI foi chamado, será executada a função UPDATEINTERFACE.
     * Os 3 parâmetros INT do sinal serão utilizados na função.
     * Trem1 e Trem2 são os objetos que podem chamar o sinal. Se um outro objeto chamar o
     * sinal UPDATEGUI, não haverá execução da função UPDATEINTERFACE
     */
    connect(trem1,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));
    connect(trem2,SIGNAL(updateGUI(int,int,int)),SLOT(updateInterface(int,int,int)));

    trem1->start();
    trem2->start();

}

//Função que será executada quando o sinal UPDATEGUI for emitido
void MainWindow::updateInterface(int id, int x, int y){
    switch(id){
    case 1: //Atualiza a posição do objeto da tela (quadrado) que representa o trem1
        ui->label_trem1->setGeometry(x,y,21,17);
        break;
    case 2: //Atualiza a posição do objeto da tela (quadrado) que representa o trem2
        ui->label_trem2->setGeometry(x,y,21,17);
        break;
    default:
        break;
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_horizontalSlider_1_valueChanged(int value)
{
    trem1->setVelocidade(value);
}

void MainWindow::on_horizontalSlider_2_valueChanged(int value)
{
    trem2->setVelocidade(value);
}