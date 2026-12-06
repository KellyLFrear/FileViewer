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
#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QClipBoard>
#include <QRegularExpression>
#include <QRegularExpressionMatch>

// Initialize Singleton Pointer
MainWindow* MainWindow::instance = nullptr;

// Retrieves Singleton Instance
MainWindow& MainWindow::getInstance(){
    if (instance == nullptr) { // If NULL/Doesn't Exist
        instance = new MainWindow(); // Creates A New Instance
    }

    return *instance; // Returns A Reference To The Instance
}

// Destroys Singleton Instance
void MainWindow::destroyInstance(){
    delete instance; // Deletes Instance
    instance = nullptr; // Sets Pointer To NULL
}

// Constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    // Initialize User Interface
    ui->setupUi(this);

    // Setup Icons (All From Lucide.dev :D)
    ui->actionOpenFile->setIcon(
        QIcon(":/frontend/icons/folder-open.svg"));

    ui->actionAutoLoad->setIcon(
        QIcon(":/frontend/icons/folder-sync.svg"));

    ui->actionStopAutoLoad->setIcon(
        QIcon(":/frontend/icons/folder-stop.svg"));

    ui->actionExit2->setIcon(
        QIcon(":/frontend/icons/exit.svg"));

    ui->actionCaptureText->setIcon(
        QIcon(":/frontend/icons/clipboard.svg"));

    ui->actionPauseTail->setIcon(
        QIcon(":/frontend/icons/circle-pause.svg"));

    ui->actionResumeTail->setIcon(
        QIcon(":/frontend/icons/circle-play.svg"));

    ui->actionCaptureText->setIcon(
        QIcon(":/frontend/icons/clipboard.svg"));

    ui->actionRegexRules->setIcon(
        QIcon(":/frontend/icons/regex.svg"));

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
        this, &MainWindow::setTargetFile);
    
    // Connect Auto Load Action
    connect(ui->actionAutoLoad, &QAction::triggered,
        this, &MainWindow::setTargetDirectory);

    // Connect Capture Text Action
    connect(ui->actionCaptureText, &QAction::triggered,
        this, &MainWindow::captureText);
    
    // Connect Add Rule Button for Regex
    connect(ui->addRuleButton, &QPushButton::clicked,
        this, &MainWindow::applyRegex);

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
    
    // Initialize directory polling timer
    dirTimer = new QTimer(this);
    dirTimer->setInterval(1000);

    // Connect timer to Auto Load
    connect(dirTimer, &QTimer::timeout, this, &MainWindow::autoLoad);

    // Initialize tailing timer
    tailingTimer = new QTimer(this);
    tailingTimer->setInterval(100);

    connect(tailingTimer, &QTimer::timeout, this, &MainWindow::tail);
}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::applyRegex()
{
    QString regex = ui->regexPatternInput->text();

    highlighter = new Highlighter(ui->logDisplay->document(), regex);
}

void MainWindow::captureText()
{
    ui->logDisplay->copy();
    QString selectedText = QApplication::clipboard()->text();

    if (!analysisWindow) {
        analysisWindow = new QPlainTextEdit(this);
        analysisWindow->setWindowFlag(Qt::Window);
        analysisWindow->setAttribute(Qt::WA_DeleteOnClose);
        analysisWindow->setWindowTitle("Text Capture");
        analysisWindow->resize(500, 400);
    }

    analysisWindow->appendPlainText(selectedText);
    analysisWindow->show();
    analysisWindow->raise();
    analysisWindow->activateWindow();
}

void MainWindow::setTargetFile()
{
    if (tailingTimer->isActive())
        tailingTimer->stop();
    
    targetFile = QFileDialog::getOpenFileName(this, "Open File", "", "Text Files (*.txt);;Log Files (*.log);;All Files (*)");

    m_pos = 0;
    m_buffer.clear();
    ui->logDisplay->clear();
    ui->filePathLabel->setText("Current File: " + targetFile);

    tailingTimer->start();
}

void MainWindow::tail()
{
    if (targetFile.isEmpty())
        return;
    
    QFile file(targetFile);

    if (!file.open(QIODevice::ReadOnly))
        return;

    const qint64 size = file.size();
    if (size < m_pos) {
        m_pos = 0;
        m_buffer.clear();
    }

    if (size == m_pos)
        return;
    
    file.seek(m_pos);
    m_buffer += file.read(size - m_pos);
    m_pos = file.pos();

    int nl;
    while ((nl = m_buffer.indexOf('\n')) != -1) {
        ui->logDisplay->appendPlainText(
            QString::fromUtf8(m_buffer.left(nl)).trimmed()
        );
        m_buffer.remove(0, nl + 1);
    }
}

void MainWindow::setTargetDirectory()
{
    // we are setting a new directory, so we need to
    // stop any active autoLoad timer before preceding
    if (dirTimer->isActive())
        dirTimer->stop();

    targetDirectory = QFileDialog::getExistingDirectory(this, "Open Directory", "", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    dirTimer->start();
}

void MainWindow::autoLoad()
{
    QDir directory(targetDirectory);

    // if the directory does not exist, then exit the function
    if (!directory.exists())
        return;
    
    // looking for files and sorting them by modification time
    QFileInfoList fileList = directory.entryInfoList(QDir::Files, QDir::Time);

    if (fileList.isEmpty())
        return;
    
    // if the file list is not empty, then the first
    // item will be the most recently modified file
    QString filePath = fileList.first().absoluteFilePath();

    QFile newestFile(filePath);

    if (!newestFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(
            this,
            "Error",
            "Unable to open the selected file"
        );
        return;
    }

    QTextStream in(&newestFile);
    QString data = in.readAll();

    ui->logDisplay->setPlainText(data);
    ui->filePathLabel->setText("Current File: " + filePath);

    newestFile.close();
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