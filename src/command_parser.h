#pragma once

#include "interface_command.h"
#include <QString>
#include <QStringList>
#include <QPointF>
#include <QMap>
#include <QObject>
#include <QFile>
#include <QTextStream>
#include <memory>


class CommandParser : public QObject
{
    Q_OBJECT
public:
    explicit CommandParser(QObject *parent = nullptr);
    
    QString parseAndExecute(const QString& commandStr);

private:
    
    std::unique_ptr<ICommand> createLineCommand(const QMap<QString, QString>& args);
    std::unique_ptr<ICommand> createTriangleCommand(const QMap<QString, QString>& args);
    std::unique_ptr<ICommand> createRectangleCommand(const QMap<QString, QString>& args);
    std::unique_ptr<ICommand> createSquareCommand(const QMap<QString, QString>& args);
    std::unique_ptr<ICommand> connectCommand(const QMap<QString, QString>& args);
    QString executeFile(const QString& filePath);

    QMap<QString, QString> parseArguments(const QStringList& args);

    bool parsePoint(const QString& str, QPointF& point);
};