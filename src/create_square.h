#pragma once

#include "interface_command.h"
#include <QPointF>
#include <QString>

class CreateSquare : public ICommand 
{
public:
    CreateSquare(const QString& name, const QPointF& p1, const QPointF& p2);
    CreateSquare(const QString& name, const QPointF& p1, const QPointF& p2,const QPointF& p3,const QPointF& p4);

    int execute() override;
    QString getLogMessage() const override;
    bool isSquareAnyOrder(const std::array<QPointF,4>& pts);

private:
    QString name_;
    QPointF p1_, p2_, p3_, p4_;
    int success;
};