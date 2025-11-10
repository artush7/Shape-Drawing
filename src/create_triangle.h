#pragma once

#include "interface_command.h"
#include <QPointF>

class CreateTriangle : public ICommand 
{
public:

    CreateTriangle(const QString& name, const QPointF& p1, const QPointF& p2, const QPointF& p3);

    int execute() override;
    QString getLogMessage() const override;

private:
    QString name_;
    QPointF p1_,p2_,p3_;
    int success_;
};