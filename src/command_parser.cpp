#include "command_parser.h"
#include "create_line.h"    
#include "create_triangle.h" 
#include "connect_command.h" 
#include "create_rectangle.h"
#include "create_square.h"


CommandParser::CommandParser(QObject* parent)
    : QObject(parent)
{
}


bool CommandParser::parsePoint(const QString& str, QPointF& point) 
{
    QString cleanStr = str;
    cleanStr = cleanStr.remove('{').remove('}').trimmed();
    QStringList parts = cleanStr.split(',');

    if (parts.size() != 2) return false;

    bool X, Y;
    qreal x = parts.at(0).trimmed().toDouble(&X);
    qreal y = parts.at(1).trimmed().toDouble(&Y);

    if (X && Y) 
    {
        point = QPointF(x, y);
        return true;
    } 
    else 
    {
        return false;
    }
}

QMap<QString, QString> CommandParser::parseArguments(const QStringList& args) 
{
    QMap<QString, QString> map;
    
    for (int i = 0; i < args.size(); ++i) 
    {
        QString current = args.at(i).trimmed();
        
        if (current.startsWith('-')) 
        {
            if (i + 1 < args.size()) 
            {
                QString value = args.at(i + 1).trimmed();
                value = value.remove('{').remove('}').trimmed();

                map.insert(current, value);
                i++; 
            } 
            else 
            {
                throw std::runtime_error("Argument " + current.toStdString() + " has no value");
            }
        }
    }
    return map;
}



std::unique_ptr<ICommand> CommandParser::createLineCommand(const QMap<QString, QString>& args) 
{
    if (!args.contains("-name") || !args.contains("-coord_1") || !args.contains("-coord_2")) 
    {
        throw std::runtime_error("Missing arguments for create_line");
    }

    QString name = args.value("-name");
    QPointF p1, p2;

    if (!parsePoint(args.value("-coord_1"), p1) || !parsePoint(args.value("-coord_2"), p2)) 
    {
        throw std::runtime_error("Coordinate formatting error");
    }
    return std::make_unique<CreateLine>(name, p1, p2); 
}


std::unique_ptr<ICommand> CommandParser::createTriangleCommand(const QMap<QString, QString>& args) 
{
    if (!args.contains("-name") || !args.contains("-coord_1") || !args.contains("-coord_2") || !args.contains("-coord_3")) 
    {
        throw std::runtime_error("Missing arguments for create_triangle.");
    }

    QString name = args.value("-name");
    QPointF p1, p2, p3;

    if (!parsePoint(args.value("-coord_1"), p1) || !parsePoint(args.value("-coord_2"), p2) || !parsePoint(args.value("-coord_3"), p3)) 
    {
        throw std::runtime_error("Coordinate formatting error");
    }
    return std::make_unique<CreateTriangle>(name, p1, p2, p3); 
}


std::unique_ptr<ICommand> CommandParser::connectCommand(const QMap<QString, QString>& args) 
{
    if (!args.contains("-object_name_1") || !args.contains("-object_name_2")) 
        throw std::runtime_error("Missing arguments for connect.");

    QString shape1Name = args.value("-object_name_1");
    QString shape2Name = args.value("-object_name_2");

    QString connectionName = shape1Name + "_to_" + shape2Name;

    return std::make_unique<ConnectCommand>( shape1Name, shape2Name);
}



std::unique_ptr<ICommand> CommandParser::createRectangleCommand(const QMap<QString, QString>& args) 
{
    if (!args.contains("-name") || !args.contains("-coord_1") || !args.contains("-coord_2"))
    {
        throw std::runtime_error("Missing arguments for create_rectangle");
    }

    QString name = args.value("-name");
    QPointF p1, p2, p3, p4;

    if (!parsePoint(args.value("-coord_1"), p1) || !parsePoint(args.value("-coord_2"), p2))
        throw std::runtime_error("Coordinate formatting error");


    if (args.contains("-coord_3") && args.contains("-coord_4"))
    {
        if (!parsePoint(args.value("-coord_3"), p3) || !parsePoint(args.value("-coord_4"), p4))
            throw std::runtime_error("Coordinate formatting error");

        return std::make_unique<CreateRectangle>(name, p1, p2, p3, p4);
    }


    return std::make_unique<CreateRectangle>(name, p1, p2);
}


std::unique_ptr<ICommand> CommandParser::createSquareCommand(const QMap<QString, QString>& args) 
{
    if (!args.contains("-name") || !args.contains("-coord_1") || !args.contains("-coord_2"))
    {
        throw std::runtime_error("Missing arguments for create_square");
    }

    QString name = args.value("-name");
    QPointF p1, p2, p3, p4;

    if (!parsePoint(args.value("-coord_1"), p1) || !parsePoint(args.value("-coord_2"), p2))
        throw std::runtime_error("Coordinate formatting error");

    if (args.contains("-coord_3") && args.contains("-coord_4"))
    {
        if (!parsePoint(args.value("-coord_3"), p3) || !parsePoint(args.value("-coord_4"), p4))
            throw std::runtime_error("Coordinate formatting error");

        return std::make_unique<CreateSquare>(name, p1, p2, p3, p4);
    }

    return std::make_unique<CreateSquare>(name, p1, p2);
}


QString CommandParser::executeFile(const QString& filePath) 
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return QString("ERROR: Cannot open file %1").arg(filePath);
    }

    QTextStream in(&file);
    QString log;

    while (!in.atEnd()) 
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QString result = parseAndExecute(line);
        log += result + "\n";
    }

    return log;
}

QString CommandParser::parseAndExecute(const QString& commandStr) 
{

    QStringList parts = commandStr.split(' ', Qt::SkipEmptyParts);
    
    if (parts.isEmpty()) return "ERROR: empty command.";

    QString commandName = parts.takeFirst().toLower();
    QStringList args = parts; 

    try 
    {
        QMap<QString, QString> map = parseArguments(args);

        std::unique_ptr<ICommand> command;
        
        if (commandName == "create_line") 
        {
            command = createLineCommand(map);

        } 
        else if (commandName == "create_triangle") 
        {
            command = createTriangleCommand(map);
        } 
        else if (commandName == "create_rectangle") 
        {
            command = createRectangleCommand(map);
        } 
        else if (commandName == "create_square") 
        {
            command = createSquareCommand(map);
        } 
        else if (commandName == "connect") 
        {
            command = connectCommand(map);
        }
        else if (commandName == "execute_file") 
        {
            if (!map.contains("-file_path"))
                throw std::runtime_error("Missing -file_path argument for execute_file");

            QString filePath = map.value("-file_path");
            QString result = executeFile(filePath);
            return result;
        }
        else 
        {
            throw std::runtime_error("unknown command" + commandName.toStdString());
        }

        int res = command->execute();
        if (res == 0) 
        {
            return command->getLogMessage(); 
        } 
        else 
        {
            return "Execution Failed: " + command->getLogMessage(); 
        }

    } 

    catch (const std::runtime_error& e) 
    {
        return QString("SYNTAX ERROR: %1").arg(e.what());
    } 

    catch (...)
    {
        return "CRITICAL ERROR:";
    }
}