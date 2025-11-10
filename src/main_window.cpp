#include "main_window.h"
#include "command_parser.h"
#include "canvas_widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDebug>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent) 
    : QMainWindow(parent), m_parser(new CommandParser(this)) 
{
    setupUiManual();

    connect(m_commandLineEdit, &QLineEdit::returnPressed, this, &MainWindow::executeCommand);
    connect(this, &MainWindow::dataChanged, m_canvasWidget, &CanvasWidget::redrawCanvas);
    
    m_logTextBrowser->append("Shape Command Processor Initialized. Ready for commands. ");
}

MainWindow::~MainWindow()
{

}

void MainWindow::setupUiManual()
{
    QWidget *central = new QWidget(this);
    this->setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QLabel *canvasLabel = new QLabel("Canvas");
    canvasLabel->setAlignment(Qt::AlignCenter);

    m_canvasWidget = new CanvasWidget();
    m_canvasWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    mainLayout->addWidget(canvasLabel);
    mainLayout->addWidget(m_canvasWidget, 10);   

    QLabel *logLabel = new QLabel("Log");
    m_logTextBrowser = new QTextBrowser();

    mainLayout->addWidget(logLabel);
    mainLayout->addWidget(m_logTextBrowser, 1);

    QLabel *cmdLabel = new QLabel("Command console");
    m_commandLineEdit = new QLineEdit();
    m_commandLineEdit->setPlaceholderText("Enter command...");

    mainLayout->addWidget(cmdLabel);
    mainLayout->addWidget(m_commandLineEdit);

    setWindowTitle("Shape Command Processor");
    resize(1100, 700);
}


void MainWindow::executeCommand()
{
    QString commandStr = m_commandLineEdit->text().trimmed();

    if (commandStr.isEmpty()) {
        return;
    }
    
    QString logMessage;
    
    try {
        logMessage = m_parser->parseAndExecute(commandStr);
        

        if (logMessage.startsWith("SUCCESS")) {
            emit dataChanged();
        }
    } catch (const std::exception& e) {
        logMessage = "Error: " + QString(e.what());
    } catch (...) {
        logMessage = "Error: Unknown exception occurred.";
    }

    m_logTextBrowser->append(logMessage);
    m_commandLineEdit->clear();
}