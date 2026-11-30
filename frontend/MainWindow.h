#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QString>

namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    // Constructor
    explicit MainWindow(QWidget *parent = nullptr);

    // Destructor
    ~MainWindow();

private:
    // User Interface
    Ui::MainWindow *ui;

    // File Operations
    void openFile();

    // File Tailing
    QTimer *tailTimer;
    QString currentFilePath;
    qint64 lastFilePosition = 0;

    void updateFile();
    void pauseTail();
    void resumeTail();
};

#endif