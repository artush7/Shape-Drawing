#pragma once

#include <QString>
#include <QPainter>

class ICommand 
{
public:

    virtual ~ICommand() {}
    
    virtual int execute() = 0; 
    
    virtual QString getLogMessage() const = 0;
};

class IShape
{
public:

    virtual void draw(QPainter& painter) const = 0;

    virtual QString toString() const = 0;

    virtual ~IShape() = default;
};