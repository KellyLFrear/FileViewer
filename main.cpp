#include <iostream>
#include <QApplication>
#include <QMainWindow>
#include <QFile>
#include <QDebug>

#include "frontend/MainWindow.h"

using namespace std;

// Note: to open, we enter .\build\FileViewer.exe into Terminal!!
// Sometimes I need to run this prior: $env:Path = "C:\Qt\6.12.0\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;" + $env:Path

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Loads Stylesheet
    QFile styleFile(":/frontend/styles/mainwindow.qss");

    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
        styleFile.close();
    }
    else {
        qWarning() << "Error: Unable To Load Stylesheet.";
    }

    // Retrieves Singleton Instance
    MainWindow& window = MainWindow::getInstance();
    window.show();

    // Runs Application And Stores It's Exit Code
    int result = app.exec();

    // Destroys Singleton Instance Before QApplication
    MainWindow::destroyInstance();

    // Returns The Exit Code
    return result;
}
