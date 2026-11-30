/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionOpenFile;
    QAction *actionAutoLoad;
    QAction *actionExit;
    QAction *actionPauseTail;
    QAction *actionResumeTail;
    QAction *actionAutoScroll;
    QAction *actionRegexRules;
    QAction *actionCaptureText;
    QAction *actionStopAutoLoad;
    QAction *actionExit2;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QLabel *filePathLabel;
    QPlainTextEdit *logDisplay;
    QMenuBar *menubar;
    QMenu *menuFile;
    QMenu *menuView;
    QMenu *menuTools;
    QStatusBar *statusbar;
    QToolBar *mainToolBar;
    QDockWidget *regexDockWidget;
    QWidget *dockWidgetContents;
    QVBoxLayout *verticalLayout_2;
    QLabel *regexPatternLabel;
    QLineEdit *regexPatternInput;
    QLabel *regexActionLabel;
    QComboBox *regexActionComboBox;
    QPushButton *addRuleButton;
    QLabel *activeRulesLabel;
    QTableWidget *regexRulesTable;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *editRuleButton;
    QPushButton *removeRuleButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(857, 589);
        actionOpenFile = new QAction(MainWindow);
        actionOpenFile->setObjectName("actionOpenFile");
        actionAutoLoad = new QAction(MainWindow);
        actionAutoLoad->setObjectName("actionAutoLoad");
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        actionPauseTail = new QAction(MainWindow);
        actionPauseTail->setObjectName("actionPauseTail");
        actionResumeTail = new QAction(MainWindow);
        actionResumeTail->setObjectName("actionResumeTail");
        actionAutoScroll = new QAction(MainWindow);
        actionAutoScroll->setObjectName("actionAutoScroll");
        actionAutoScroll->setCheckable(true);
        actionRegexRules = new QAction(MainWindow);
        actionRegexRules->setObjectName("actionRegexRules");
        actionCaptureText = new QAction(MainWindow);
        actionCaptureText->setObjectName("actionCaptureText");
        actionStopAutoLoad = new QAction(MainWindow);
        actionStopAutoLoad->setObjectName("actionStopAutoLoad");
        actionExit2 = new QAction(MainWindow);
        actionExit2->setObjectName("actionExit2");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        filePathLabel = new QLabel(centralwidget);
        filePathLabel->setObjectName("filePathLabel");
        filePathLabel->setTextFormat(Qt::TextFormat::PlainText);
        filePathLabel->setWordWrap(true);

        verticalLayout->addWidget(filePathLabel);

        logDisplay = new QPlainTextEdit(centralwidget);
        logDisplay->setObjectName("logDisplay");
        logDisplay->setLineWrapMode(QPlainTextEdit::LineWrapMode::NoWrap);
        logDisplay->setReadOnly(true);

        verticalLayout->addWidget(logDisplay);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 857, 33));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        menuView = new QMenu(menubar);
        menuView->setObjectName("menuView");
        menuTools = new QMenu(menubar);
        menuTools->setObjectName("menuTools");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);
        mainToolBar = new QToolBar(MainWindow);
        mainToolBar->setObjectName("mainToolBar");
        mainToolBar->setMovable(false);
        mainToolBar->setFloatable(false);
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, mainToolBar);
        regexDockWidget = new QDockWidget(MainWindow);
        regexDockWidget->setObjectName("regexDockWidget");
        regexDockWidget->setMinimumSize(QSize(250, 334));
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName("dockWidgetContents");
        verticalLayout_2 = new QVBoxLayout(dockWidgetContents);
        verticalLayout_2->setObjectName("verticalLayout_2");
        regexPatternLabel = new QLabel(dockWidgetContents);
        regexPatternLabel->setObjectName("regexPatternLabel");

        verticalLayout_2->addWidget(regexPatternLabel);

        regexPatternInput = new QLineEdit(dockWidgetContents);
        regexPatternInput->setObjectName("regexPatternInput");
        regexPatternInput->setClearButtonEnabled(true);

        verticalLayout_2->addWidget(regexPatternInput);

        regexActionLabel = new QLabel(dockWidgetContents);
        regexActionLabel->setObjectName("regexActionLabel");

        verticalLayout_2->addWidget(regexActionLabel);

        regexActionComboBox = new QComboBox(dockWidgetContents);
        regexActionComboBox->addItem(QString());
        regexActionComboBox->addItem(QString());
        regexActionComboBox->setObjectName("regexActionComboBox");

        verticalLayout_2->addWidget(regexActionComboBox);

        addRuleButton = new QPushButton(dockWidgetContents);
        addRuleButton->setObjectName("addRuleButton");

        verticalLayout_2->addWidget(addRuleButton);

        activeRulesLabel = new QLabel(dockWidgetContents);
        activeRulesLabel->setObjectName("activeRulesLabel");

        verticalLayout_2->addWidget(activeRulesLabel);

        regexRulesTable = new QTableWidget(dockWidgetContents);
        if (regexRulesTable->columnCount() < 2)
            regexRulesTable->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        regexRulesTable->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        regexRulesTable->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        regexRulesTable->setObjectName("regexRulesTable");
        regexRulesTable->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        regexRulesTable->setAlternatingRowColors(true);
        regexRulesTable->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        regexRulesTable->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        regexRulesTable->horizontalHeader()->setStretchLastSection(true);
        regexRulesTable->verticalHeader()->setVisible(false);

        verticalLayout_2->addWidget(regexRulesTable);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        editRuleButton = new QPushButton(dockWidgetContents);
        editRuleButton->setObjectName("editRuleButton");

        horizontalLayout_2->addWidget(editRuleButton);

        removeRuleButton = new QPushButton(dockWidgetContents);
        removeRuleButton->setObjectName("removeRuleButton");

        horizontalLayout_2->addWidget(removeRuleButton);


        verticalLayout_2->addLayout(horizontalLayout_2);

        regexDockWidget->setWidget(dockWidgetContents);
        MainWindow->addDockWidget(Qt::DockWidgetArea::RightDockWidgetArea, regexDockWidget);

        menubar->addAction(menuFile->menuAction());
        menubar->addAction(menuView->menuAction());
        menubar->addAction(menuTools->menuAction());
        menuFile->addAction(actionOpenFile);
        menuFile->addAction(actionAutoLoad);
        menuFile->addAction(actionStopAutoLoad);
        menuFile->addAction(actionExit2);
        menuView->addAction(actionPauseTail);
        menuView->addAction(actionAutoScroll);
        menuTools->addAction(actionRegexRules);
        menuTools->addSeparator();
        menuTools->addAction(actionCaptureText);
        mainToolBar->addAction(actionOpenFile);
        mainToolBar->addAction(actionAutoLoad);
        mainToolBar->addAction(actionPauseTail);
        mainToolBar->addAction(actionResumeTail);
        mainToolBar->addAction(actionCaptureText);
        mainToolBar->addAction(actionRegexRules);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "File Viewer", nullptr));
        actionOpenFile->setText(QCoreApplication::translate("MainWindow", "Open File", nullptr));
        actionAutoLoad->setText(QCoreApplication::translate("MainWindow", "Auto-Load Folder", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        actionPauseTail->setText(QCoreApplication::translate("MainWindow", "Pause Tail", nullptr));
        actionResumeTail->setText(QCoreApplication::translate("MainWindow", "Resume Tail", nullptr));
        actionAutoScroll->setText(QCoreApplication::translate("MainWindow", "Auto-Scroll", nullptr));
        actionRegexRules->setText(QCoreApplication::translate("MainWindow", "Regex Rules", nullptr));
        actionCaptureText->setText(QCoreApplication::translate("MainWindow", "Capture Text", nullptr));
        actionStopAutoLoad->setText(QCoreApplication::translate("MainWindow", "Stop Auto-Load", nullptr));
        actionExit2->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        filePathLabel->setText(QCoreApplication::translate("MainWindow", "Current File: No File Selected", nullptr));
        logDisplay->setPlaceholderText(QCoreApplication::translate("MainWindow", "No File Selected", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
        menuView->setTitle(QCoreApplication::translate("MainWindow", "View", nullptr));
        menuTools->setTitle(QCoreApplication::translate("MainWindow", "Tools", nullptr));
        mainToolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar", nullptr));
        regexDockWidget->setWindowTitle(QCoreApplication::translate("MainWindow", "Regular Expressions", nullptr));
        regexPatternLabel->setText(QCoreApplication::translate("MainWindow", "Regex Pattern:", nullptr));
        regexPatternInput->setText(QString());
        regexPatternInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter Regular Expression", nullptr));
        regexActionLabel->setText(QCoreApplication::translate("MainWindow", "Action:", nullptr));
        regexActionComboBox->setItemText(0, QCoreApplication::translate("MainWindow", "Highlight", nullptr));
        regexActionComboBox->setItemText(1, QCoreApplication::translate("MainWindow", "Filter", nullptr));

        addRuleButton->setText(QCoreApplication::translate("MainWindow", "Add Rule", nullptr));
        activeRulesLabel->setText(QCoreApplication::translate("MainWindow", "Active Rules:", nullptr));
        QTableWidgetItem *___qtablewidgetitem = regexRulesTable->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "Patterns", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = regexRulesTable->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Actions", nullptr));
        editRuleButton->setText(QCoreApplication::translate("MainWindow", "Edit Rule", nullptr));
        removeRuleButton->setText(QCoreApplication::translate("MainWindow", "Remove Rule", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
