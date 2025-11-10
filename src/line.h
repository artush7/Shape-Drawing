#pragma once

#include "shape.h"

class Line : public Shape 
{
public:
    Line(const QString& name, const QPointF& p1, const QPointF& p2);
    
    void draw(QPainter& painter) const override;
    QPointF getCenter() const override;

private:
    QPointF p1_, p2_;
};