#include "create_line.h"
#include "shape_manager.h"
#include "line.h" 
#include <QDebug>
#include <memory>


CreateLine::CreateLine(const QString& name, const QPointF& p1, const QPointF& p2)
    : name_(name), p1_(p1), p2_(p2)
{

}


int CreateLine::execute() 
{

    if (ShapeManager::instance()->findShapeByName(name_) != nullptr) 
    {
        success = 1;
        return success;
    }

    if(p1_ == p2_)
    {
        success = 2;
        return success;
    }
    std::unique_ptr<Shape> line = std::make_unique<Line>(name_, p1_, p2_);
    
    ShapeManager::instance()->addShape(std::move(line));
    
    success = 0;
    return success;
}


QString CreateLine::getLogMessage() const
{
    if (success == 0 ) 
    {
        return QString("SUCCESS: Line '%1' was created").arg(name_);
    }
    else if (success == 1) 
    {
        return QString("ERROR: Figure with name '%1' already exists").arg(name_);
    }
    else if (success == 2) 
    {
        return QString("ERROR: coordinates are the same");
    }
    else
    {
        return QString("ERROR: unknown error");
    }
}