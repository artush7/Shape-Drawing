#pragma once

#include <QMainWindow>
#include <QLineEdit> 
#include <QTextBrowser> 

class CanvasWidget; 
class CommandParser; 

class MainWindow : public QMainWindow 
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void dataChanged(); 

private slots:
    void executeCommand(); 

private:

    QTextBrowser *m_logTextBrowser = nullptr;
    QLineEdit *m_commandLineEdit = nullptr;
    CanvasWidget *m_canvasWidget = nullptr;
    
    CommandParser *m_parser = nullptr;
    
    void setupUiManual();
};