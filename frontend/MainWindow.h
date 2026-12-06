#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "Highlighter.h"

#include <vector>

#include <QMainWindow>
#include <QTimer>
#include <QString>
#include <QPointer>
#include <QPlainTextEdit>

namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

    public:
        // Retrieves Singleton Instance
        static MainWindow& getInstance();

        // Destroy Singleton Instance
        static void destroyInstance();

        // Prevents Copying
        MainWindow(const MainWindow&) = delete;

        // Prevents Copy Assignment
        MainWindow& operator=(const MainWindow&) = delete;

    private:
        // Singleton Instance
        static MainWindow* instance;

        // Private Constructor
        explicit MainWindow(QWidget *parent = nullptr);

        // Private Destructor
        ~MainWindow();
    
        // User Interface
        Ui::MainWindow *ui;

        // File Operations
        // Auto Load Operations
        void setTargetDirectory();
        void autoLoad();

        // Auto Load
        QTimer* dirTimer;
        QString targetDirectory;
        QString newestFile;

        void setTargetFile();
        void tail();

        QTimer* tailingTimer;
        QString targetFile;
        qint64 m_pos = 0;
        QByteArray m_buffer;

        // Text Capture
        void captureText();

        QPointer<QPlainTextEdit> analysisWindow;

        // Regex
        void addRegex();
        void removeRegex();

        Highlighter* highlighter;

        // File Tailing

        void switchToFile(const QString& path);
        void pauseTail();
        void resumeTail();
};

#endif