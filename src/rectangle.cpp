#include "rectangle.h"
#include <QPolygonF>
#include <QPainter>
#include <QFontMetricsF>

Rectangle::Rectangle(const QString& name, const QPointF& point1, const QPointF& point2)
{
    qreal left   = qMin(point1.x(), point2.x());
    qreal right  = qMax(point1.x(), point2.x());
    qreal top    = qMin(point1.y(), point2.y());
    qreal bottom = qMax(point1.y(), point2.y());

    p1_ = QPointF(left, top);      
    p2_ = QPointF(right, top);   
    p3_ = QPointF(right, bottom);  
    p4_ = QPointF(left, bottom);   

    name_ = name;
}

Rectangle::Rectangle(const QString& name, const QPointF& point1, const QPointF& point2,const QPointF& point3, const QPointF& point4)
{
    p1_ = point1;
    p2_ = point2;
    p3_ = point3;
    p4_ = point4;
    name_ = name;
}

void Rectangle::draw(QPainter& painter) const
{
    QPolygonF polygon;
    polygon << p1_ << p2_ << p3_ << p4_;


    QPen pen(Qt::transparent);
    pen.setCosmetic(true);
    painter.setPen(pen);

    painter.setBrush(QBrush(Qt::blue));

    painter.drawPolygon(polygon);


    QPointF center = getCenter();

    QRectF bounds = polygon.boundingRect();
    QFont font = painter.font();
    font.setPointSizeF(qMin(bounds.width(), bounds.height()) * 0.085);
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

QPointF Rectangle::getCenter() const
{
    qreal x = (p1_.x() + p3_.x()) / 2;
    qreal y = (p1_.y() + p3_.y()) / 2;
    return QPointF(x, y);
}
