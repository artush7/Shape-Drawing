#pragma once

#include "line.h" 
#include "shape.h" 

class ConnectLine : public Line 
{
public:
    ConnectLine(const QString& name, Shape* s1, Shape* s2)
        : Line(name, s1->getCenter(), s2->getCenter()) 
    {}
};