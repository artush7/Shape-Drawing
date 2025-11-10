#pragma once

#include "interface_command.h" 

class ConnectCommand : public ICommand 
{
public:
    ConnectCommand(const QString& shape1Name, const QString& shape2Name);

    int execute() override;
    QString getLogMessage() const override;

private:
    QString connectionName; 
    QString shape1Name;     
    QString shape2Name;  
    int success;
};