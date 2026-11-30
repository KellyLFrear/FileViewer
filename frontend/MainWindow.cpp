#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QHeaderView>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

// Constructor
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    // Initialize User Interface
    ui->setupUi(this);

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

    // Closes File
    file.close();
}