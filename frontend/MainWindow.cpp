#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "StaticFactory.h"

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

    // Initializing highlighter
    highlighter = qobject_cast<Highlighter*>(StaticFactory::makeHighlighter(ui->logDisplay->document()));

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
        this, &MainWindow::addRegex);

    // Connect Remove Rule Button for Regex
    connect(ui->removeRuleButton, &QPushButton::clicked,
        this, &MainWindow::removeRegex);

    // Connect Pause Tail Action
    connect(ui->actionPauseTail, &QAction::triggered,
            this, &MainWindow::pauseTail);

    // Connect Resume Tail Action
    connect(ui->actionResumeTail, &QAction::triggered,
            this, &MainWindow::resumeTail);
    
    // Initialize directory polling timer
    dirTimer = new QTimer(this);
    dirTimer->setInterval(100);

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

void MainWindow::addRegex()
{
    QString regex = ui->regexPatternInput->text().trimmed();

    if (regex.isEmpty())
        return;

    if (!highlighter->addPattern(regex)) {
        return;
    }

    int row = ui->regexRulesTable->rowCount();
    ui->regexRulesTable->insertRow(row);
    ui->regexRulesTable->setItem(row, 0, new QTableWidgetItem(regex));
    ui->regexRulesTable->scrollToBottom();
    ui->regexPatternInput->clear();
}

void MainWindow::removeRegex()
{
    int row = ui->regexRulesTable->currentRow();

    if (row >= 0) {
        if (highlighter->removePattern(row))
            ui->regexRulesTable->removeRow(row);
    } 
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

void MainWindow::switchToFile(const QString &path)
{
    targetFile = path;
    m_pos = 0;
    m_buffer.clear();
    ui->logDisplay->clear();
    ui->filePathLabel->setText("Current File: " + targetFile);
}

void MainWindow::setTargetFile()
{
    const QString file = QFileDialog::getOpenFileName(
        this, "Open File", "",
        "Text Files (*.txt);;Log Files (*.log);;All Files (*)");

    if (file.isEmpty())          // user cancelled: keep whatever was running
        return;

    // Single-file mode: turn off directory mode
    dirTimer->stop();
    tailingTimer->stop();

    switchToFile(file);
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
    const QString dir = QFileDialog::getExistingDirectory(
        this, "Open Directory", "",
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if (dir.isEmpty())           // user cancelled
        return;

    // Directory mode: autoLoad() drives tail(), so the tailing timer isn't needed
    tailingTimer->stop();
    dirTimer->stop();

    targetDirectory = dir;
    targetFile.clear();          // makes autoLoad() pick the newest file on its first tick
    m_pos = 0;
    m_buffer.clear();
    ui->logDisplay->clear();

    dirTimer->start();
}

void MainWindow::autoLoad()
{
    if (targetDirectory.isEmpty())
        return;

    QDir directory(targetDirectory);
    if (!directory.exists())
        return;

    // Newest modified file comes first
    const QFileInfoList fileList = directory.entryInfoList(QDir::Files, QDir::Time);
    if (fileList.isEmpty())
        return;

    const QFileInfo &newest = fileList.first();
    const QString newestPath = newest.absoluteFilePath();

    if (newestPath != targetFile) {
        const QFileInfo current(targetFile);

        // Switch only if the other file is strictly newer, or the current one is gone.
        // This stops two files written at the same moment from bouncing back and forth.
        if (targetFile.isEmpty() || !current.exists()
            || newest.lastModified() > current.lastModified()) {
            switchToFile(newestPath);
        }
    }

    // Read whatever is new in the current file
    tail();
}

// Function That'll Pause File Tailing
void MainWindow::pauseTail()
{
    tailingTimer->stop();
}

// Function That'll Resume File Tailing
void MainWindow::resumeTail()
{
    tailingTimer->start();
}
