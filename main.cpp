#include <iostream>
#include <QApplication>
#include <QMainWindow>

#include "frontend/MainWindow.h"

using namespace std;

// Note: to open, we enter .\build\FileViewer.exe into Terminal!!
// Somethimes I need to run this prior: $env:Path = "C:\Qt\6.12.0\mingw_64\bin;C:\Qt\Tools\mingw1510_64\bin;" + $env:Path

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
