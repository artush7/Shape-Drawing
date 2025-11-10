#include "connect_command.h"
#include "shape_manager.h" 
#include "connect_line.h"  
#include <memory>    

ConnectCommand::ConnectCommand(const QString& shape1Name, const QString& shape2Name)
    : shape1Name(shape1Name), shape2Name(shape2Name), success(-1)
{
    connectionName = shape1Name + "_to_" + shape2Name; 

}

int ConnectCommand::execute() 
{

    if (ShapeManager::instance()->findShapeByName(connectionName)) 
    {
        success = 1; 
        return success;
    }

    Shape* shape1 = ShapeManager::instance()->findShapeByName(shape1Name);
    if (!shape1) 
    {
        success = 2;
        return success;
    }

    Shape* shape2 = ShapeManager::instance()->findShapeByName(shape2Name);
    if (!shape2) 
    {
        success = 3;
        return success;
    }


    auto newConnectLine = std::make_unique<ConnectLine>(connectionName, shape1, shape2);

    ShapeManager::instance()->addShape(std::move(newConnectLine));

    success = 0;
    return success;
}

QString ConnectCommand::getLogMessage() const
{
    if (success == 0) 
    {
        return QString("SUCCESS: Connection  was created between '%1' and '%2'")
            .arg(shape1Name)
            .arg(shape2Name);
    }

    else if (success == 1)
    {
        return QString("ERROR: Connection '%1' already exists").arg(connectionName);
    }

    else if (success == 2) 
    {
        return QString("ERROR: Shape '%1' not found").arg(shape1Name);
    } 
    else if (success == 3) 
    {
        return QString("ERROR: Shape '%1' not found").arg(shape2Name);
    }
    else 
    {
        return QString("ERROR: Unknown error");
    }
}