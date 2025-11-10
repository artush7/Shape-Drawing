#include "line.h"

Line::Line(const QString& name, const QPointF& p1, const QPointF& p2) 
{
    p1_ = p1;
    p2_ = p2;
    name_ = name;
}

void Line::draw(QPainter& painter) const 
{
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(p1_, p2_);
}

QPointF Line::getCenter() const 
{
    qreal x = (p1_.x() + p2_.x()) / 2;
    qreal y = (p1_.y() + p2_.y()) / 2;
    return QPointF(x, y);
}