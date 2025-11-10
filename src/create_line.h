#pragma once

#include "interface_command.h"
#include <QPointF>    
#include <QString>

class CreateLine : public ICommand 
{
public:
    CreateLine(const QString& name, const QPointF& p1, const QPointF& p2);

    int execute() override; 
    QString getLogMessage() const override;

private:
    QString name_;
    QPointF p1_,p2_;

    
    int success; 
};