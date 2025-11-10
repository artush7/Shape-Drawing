#include "canvas_widget.h"
#include "shape.h"
#include <QDebug>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent)
{
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setAutoFillBackground(true);
    setPalette(pal);
}

void CanvasWidget::redrawCanvas() 
{
    qDebug() << "CanvasWidget: Redrawing canvas triggered.";
    update();
}

void CanvasWidget::paintEvent(QPaintEvent *event) 
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.translate(width() / 2.0, height() / 2.0);

    painter.scale(1, -1);


    QPen pen(Qt::black);
    pen.setCosmetic(true);
    painter.setPen(pen);

    const auto& shapes = ShapeManager::instance()->getAllShapes();
    for (auto& shape : shapes)
    {
        shape->draw(painter); 
    }
}
