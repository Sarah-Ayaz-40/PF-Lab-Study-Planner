#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "pet.h"
#include <QTimer>       //fires a signal every second
#include <QElapsedTimer>        //measures the real time

#include <QMainWindow>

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

    void updateCatTab();      // moved inside the class (public, so groupmates can call it)

private slots:
    void onStartStopButtonClicked();

private:
    Ui::MainWindow *ui;
    Pet pet;                  // the cat's HP/EXP data, create a vairable names pet which stores that pet's specific data

    QTimer *tickTimer;  //tickTimer is the name of the alarm clock which fires the signal at regular intervals. It is a pointer because QTimer lives somewhere in the memomry, hte pointer points to it.
    QElapsedTimer sessionClock;     //measures the actual time after the timer starts.
    bool sessionRunning = false;
    void updateTimerLabel();        //declared here but defined in maniwindow.cpp. It is in Private because noone else needs to use it
};

#endif // MAINWINDOW_H