#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "pet.h"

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

private:
    Ui::MainWindow *ui;
    Pet pet;                  // the cat's HP/EXP data, create a vairable names pet which stores that pet's specific data
};

#endif // MAINWINDOW_H