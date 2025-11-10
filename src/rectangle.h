#pragma once

#include "shape.h"


class Rectangle : public Shape 
{
public:
    Rectangle(const QString& name, const QPointF& p1, const QPointF& p2);

    Rectangle(const QString& name, const QPointF& p1, const QPointF& p2, const QPointF& p3, const QPointF& p4);
    
    void draw(QPainter& painter) const override;

    QPointF getCenter() const override;

private:
    QPointF p1_, p2_,p3_,p4_;
};