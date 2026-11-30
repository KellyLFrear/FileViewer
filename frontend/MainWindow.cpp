#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QHeaderView>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QTextCursor>
#include <QScrollBar>
#include <QIcon>
#include <QSize>

// Constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    // Initialize User Interface
    ui->setupUi(this);

    // Setup Icons (All From Lucide.dev :D)
    ui->actionOpenFile->setIcon(
        QIcon("frontend/icons/folder-open.svg"));

    ui->actionAutoLoad->setIcon(
        QIcon("frontend/icons/folder-sync.svg"));

    ui->actionStopAutoLoad->setIcon(
        QIcon("frontend/icons/folder-stop.svg"));

    ui->actionExit2->setIcon(
        QIcon("frontend/icons/exit.svg"));

    ui->actionCaptureText->setIcon(
        QIcon("frontend/icons/clipboard.svg"));

    ui->actionPauseTail->setIcon(
        QIcon("frontend/icons/circle-pause.svg"));

    ui->actionResumeTail->setIcon(
        QIcon("frontend/icons/circle-play.svg"));

    ui->actionCaptureText->setIcon(
        QIcon("frontend/icons/clipboard.svg"));

    ui->actionRegexRules->setIcon(
        QIcon("frontend/icons/regex.svg"));

    // Configure Toolbar Icon Appearance
    ui->mainToolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    ui->mainToolBar->setIconSize(QSize(18, 18));

    // Configure Auto-Scroll Action
    ui->actionAutoScroll->setCheckable(true); // Note: I Wasn't Able To Enable This In The .ui
    ui->actionAutoScroll->setChecked(true);

    // Configure Regex Table Column Widths
    ui->regexRulesTable->horizontalHeader()->setStretchLastSection(false);
    ui->regexRulesTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    // Connect Exit Action
    connect(ui->actionExit2, &QAction::triggered,
        this, &QWidget::close);

    // Connect Regex Rules Action
    connect(ui->actionRegexRules, &QAction::triggered,
        this, [this]() {
            ui->regexDockWidget->setVisible(
                !ui->regexDockWidget->isVisible()
            );
        });

    // Connect Open File Action
    connect(ui->actionOpenFile, &QAction::triggered,
        this, &MainWindow::openFile);

    // Initialize File Tailing Timer
    tailTimer = new QTimer(this);
    tailTimer->setInterval(1000);

    // Connect Timer To File Update Function
    connect(tailTimer, &QTimer::timeout,
            this, &MainWindow::updateFile);

    // Connect Pause Tail Action
    connect(ui->actionPauseTail, &QAction::triggered,
            this, &MainWindow::pauseTail);

    // Connect Resume Tail Action
    connect(ui->actionResumeTail, &QAction::triggered,
            this, &MainWindow::resumeTail);

}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}

// Function That'll Allow The User To Open A File
void MainWindow::openFile()
{
    // Open File Selection Dialog
    QString filePath = QFileDialog::getOpenFileName(this, "Open File", "", "Text Files (*.txt);;Log Files (*.log);;All Files (*)");

    // Checks If User Cancelled
    if (filePath.isEmpty()) { // If The Path Is Empty
        return;
    }

    // Open Selected File
    QFile file(filePath);

    // Checks If File Can Be Opened
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(
            this,
            "Error",
            "Unable to open the selected file."
        );
        return;
    }

    // Reads The File Contents
    QTextStream in(&file);
    QString content = in.readAll();

    // Displays File Contents
    ui->logDisplay->setPlainText(content);

    // Updates Current File Path
    ui->filePathLabel->setText("Current File: " + filePath);

    // Stores Current File Information
    currentFilePath = filePath;
    lastFilePosition = file.pos();

    // Closes File
    file.close();

    // Start File Tailing
    tailTimer->start();
}

// Update File Function
void MainWindow::updateFile()
{
    // Check If A File Is Selected
    if (currentFilePath.isEmpty()) {
        return;
    }

    // Open Current File
    QFile file(currentFilePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    // Check If File Was Truncated
    if (file.size() < lastFilePosition) {
        lastFilePosition = 0;
        ui->logDisplay->clear();
    }

    // Check For New Content
    if (file.size() > lastFilePosition) {

        // Move To Last Read Position
        if (!file.seek(lastFilePosition)) {
            return;
        }

        // Read New Content
        QTextStream in(&file);
        QString newContent = in.readAll();

        // Stores Current Scroll Position
        QScrollBar *scrollBar = ui->logDisplay->verticalScrollBar();
        int scrollPosition = scrollBar->value();

        // Adds The New Lines
        QTextCursor cursor(ui->logDisplay->document());
        cursor.movePosition(QTextCursor::End);
        cursor.insertText(newContent);

        // Check If Auto-Scroll Is Enabled
        if (ui->actionAutoScroll->isChecked()) {
            scrollBar->setValue(scrollBar->maximum());
        }
        else {
            scrollBar->setValue(scrollPosition);
        }
        // Update Last Read Position
        lastFilePosition = file.pos();
    }

    file.close();
}

// Function That'll Pause File Tailing
void MainWindow::pauseTail()
{
    tailTimer->stop();
}

// Function That'll Resume File Tailing
void MainWindow::resumeTail()
{
    if (!currentFilePath.isEmpty()) {
        updateFile();
        tailTimer->start();
    }
}