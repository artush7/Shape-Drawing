#pragma once

#include "interface_command.h"
#include <QPointF>
#include <QString>

class CreateRectangle : public ICommand 
{
public:
    CreateRectangle(const QString& name, const QPointF& p1, const QPointF& p2, const QPointF& p3, const QPointF& p4);
    CreateRectangle(const QString& name, const QPointF& p1, const QPointF& p2);

    int execute() override;
    QString getLogMessage() const override;
    bool isRectangleAnyOrder(const std::array<QPointF, 4>& points);

private:
    QString name_;
    QPointF p1_, p2_, p3_, p4_;
    int success;
};