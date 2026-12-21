#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "pet.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    updateCatTab();

}

void MainWindow::updateCatTab()
{
    ui->hpBar->setValue(pet.hp);
    ui->expBar->setValue(pet.exp);
    ui->levelLabel->setText("Level " + QString::number(pet.level));
    QString files[5]  = {"ecstatic", "wellfed", "content", "hungry", "starving"};
    QString labels[5] = {"Ecstatic", "Well fed", "Content", "Hungry", "Starving"};
    int s = pet.state();

    ui->catLabel->setPixmap(QPixmap(":/new/prefix1/images/cat_" + files[s] + ".png"));
    ui->stateLabel->setText(labels[s]);


}


MainWindow::~MainWindow()
{
    delete ui;
}
