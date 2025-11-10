#pragma once

#include <QWidget>
#include <QPainter>
#include "shape_manager.h"

class CanvasWidget : public QWidget 
{
    Q_OBJECT

public:
    CanvasWidget(QWidget *parent = nullptr);
    
protected:
    void paintEvent(QPaintEvent *event) override;

public slots:
    void redrawCanvas(); 
};