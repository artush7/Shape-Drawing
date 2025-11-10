#pragma once

#include "shape.h"

class Triangle : public Shape 
{
public:
    Triangle(const QString& name, const QPointF& p1, const QPointF& p2,const QPointF& p3);
    
    void draw(QPainter& painter) const override;
    QPointF getCenter() const override;

private:
    QPointF p1_, p2_,p3_;
};