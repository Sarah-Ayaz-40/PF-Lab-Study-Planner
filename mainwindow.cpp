#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "pet.h"
#include <QMessageBox>      //to make popups

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->startStopButton, &QPushButton::clicked, this, &MainWindow::onStartStopButtonClicked);
    tickTimer = new QTimer(this);      //the actual timer, the pointer points to it so that we can access it
    connect(tickTimer, &QTimer::timeout,this,&MainWindow::updateTimerLabel);

    updateCatTab();

}


void MainWindow::updateCatTab()
{
    ui->hpBar->setValue(pet.hp);
    ui->expBar->setValue(pet.exp);
    ui->levelLabel->setText( QString::number(pet.level));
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

void MainWindow::onStartStopButtonClicked()     //this code runs automatically when we click the Start/Stop button
{
    if (!sessionRunning){
        sessionClock.start();       //starts the sessionClock, meaning starts measuring the time
        tickTimer->start(1000);        //sends signal every 1000ms/1s, this is not to calculate the time but to upate the ui to show time(when we start tickTimer, it calls uodateTimerLabel() every 1000ms)
        sessionRunning = true;
        ui->startStopButton->setText("Stop");   //after the session start, the button's text changes to stop
    }
    else{       //will be true when a session is running, basically these are things to do when we want to stop the timer
        tickTimer->stop();      //stops sending signal so the ui stop updating the clock
        int minutes = sessionClock.elapsed()/60000;        //sessionClock doesnot need to be stopped. When we start it,
                                                            //it records the time and then when we call it again it records the time and calculates the milliseconds between the two time intervals
                                                            // 1 min = 60s = 60000ms so /60000 calculates the time in mins. Rounded to whole number because minutes is of integer datatype.
        int expGained = minutes;
        int HpGained = minutes /10;

        QString mins = QString::number(minutes);
        QString hp = QString::number(HpGained);
        QString exp = QString::number(expGained);
        QString msg = QString("Focus time:" + mins + "min\nEXP gained: " + exp + "\nHP gained:" + hp);
        QMessageBox::information(this, "Session complete", msg);

        pet.addExp(expGained);        //adds Exp equal to the amount of minutes (1min = 1exp)
        pet.gainHP(HpGained);     //1Hp for every 10 minutes
        sessionRunning = false;
        ui->startStopButton->setText("Start");      //changes the text of the button back to Start
        ui->timerLabel->setText("00:00:00");        //the timer shows 0 again
        updateCatTab();     //updates the cat ui, calculates teh level, cat images change automatically
    }
}

void MainWindow::updateTimerLabel()
{
    int s = sessionClock.elapsed() / 1000;      // coverts total time into seconds
    int hours = s/3600;     //converts seconds into hours
    int minutes = (s/60) % 60;      // s/60 converts into total minutes passed but we want the monutes after an hour.
                                    //so we do %60 which divided the minute by 60, converting it into hours and gives back the remaining minutes (remainder)
    int seconds = s % 60; // divides by 60, converting into minutes, giving back the remaining seconds (remainder)

    QString h = QString::number(hours);
    QString m = QString::number(minutes);
    QString sec = QString:: number(seconds);
    if (hours < 10)
        h = "0" + h;
    if (minutes < 10)
        m = "0" + m;
    if (seconds < 10)
        sec = "0" + sec;
    ui->timerLabel->setText(h + ":" + m + ":" + sec );
}

