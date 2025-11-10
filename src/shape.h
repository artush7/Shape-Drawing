#pragma once

#include <QPainter>
#include <QString>
#include <QPointF>

class Shape 
{
public:

    virtual ~Shape() {} 

    virtual void draw(QPainter& painter) const = 0;
    virtual QPointF getCenter() const = 0;

    QString getName() const { return name_; }

protected:
    QString name_;
};