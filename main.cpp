#include <iostream>
#include <QApplication>
#include <QMainWindow>

using namespace std;

// Note: to open, we enter .\build\FileViewer.exe into Terminal!!

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle("FileViewer");
    window.resize(800, 600);
    window.show();

    return app.exec();
}
