#pragma once

#include "rectangle.h"

class Square : public Rectangle 
{
public:

    Square(const QString& name, const QPointF& p1, const QPointF& p2)
        : Rectangle(name, p1, p2) 
    {} 

    Square(const QString& name, const QPointF& p1, const QPointF& p2,const QPointF& p3, const QPointF& p4)
        : Rectangle(name, p1, p2, p3, p4)
    {}
};