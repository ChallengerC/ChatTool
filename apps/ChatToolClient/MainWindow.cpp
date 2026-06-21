#include "MainWindow.h"
#include "GUI/LoginDialog.h"

#include <QApplication>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent)
: QMainWindow(parent)
{
    //
    LoginDialog loginDialog;
    if (loginDialog.exec() != QDialog::Accepted) 
    {
        close();
        return;
    }
}
