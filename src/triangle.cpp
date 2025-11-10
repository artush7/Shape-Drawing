#include "triangle.h"
#include <QPolygonF>
#include <cmath>

Triangle::Triangle(const QString& name, const QPointF& p1, const QPointF& p2, const QPointF& p3) 
{
    p1_ = p1;
    p2_ = p2;
    p3_ = p3;
    name_ = name; 
}

void Triangle::draw(QPainter& painter) const 
{
    QPolygonF polygon;

    polygon.append(p1_);
    polygon.append(p2_);
    polygon.append(p3_);

    QPen pen(Qt::transparent);
    pen.setCosmetic(true);
    painter.setPen(pen);

    painter.setBrush(QBrush(Qt::blue));

    painter.drawPolygon(polygon);


    QPointF center = getCenter();

    QRectF bounds = polygon.boundingRect();
    QFont font = painter.font();
    font.setPointSizeF(qMin(bounds.width(), bounds.height()) * 0.07);
    painter.setFont(font);


    QString cleanName = name_;
    cleanName.remove('{');
    cleanName.remove('}');


    QFontMetricsF fm(font);
    qreal textWidth = fm.width(cleanName);
    qreal textHeight = fm.height();

    painter.save();
    painter.translate(center);
    painter.scale(1, -1);  
    painter.setPen(Qt::white);

    painter.drawText(QPointF(-textWidth / 2, textHeight / 2), cleanName);
    painter.restore();
}     


QPointF Triangle::getCenter() const 
{
    qreal x = (p1_.x() + p2_.x() + p3_.x()) / 3;
    qreal y = (p1_.y() + p2_.y() + p3_.y()) / 3;
    
    return QPointF(x, y);
}