#include "create_triangle.h"
#include "shape_manager.h" 
#include "triangle.h"    
#include <memory>           

CreateTriangle::CreateTriangle(const QString& name, const QPointF& p1, const QPointF& p2, const QPointF& p3)
{
    name_ = name;
    p1_ = p1;
    p2_ = p2;
    p3_ = p3;

}


bool isValidTriangle(const QPointF& p1, const QPointF& p2, const QPointF& p3)
{
    if (p1 == p2 || p1 == p3 || p2 == p3)
        return false;


    double cross = (p2.x() - p1.x()) * (p3.y() - p1.y()) - (p2.y() - p1.y()) * (p3.x() - p1.x());

    if (std::abs(cross) < 1e-6) 
        return false;

    return true; 
}

int CreateTriangle::execute() 
{

    if (ShapeManager::instance()->findShapeByName(name_) != nullptr) 
    {
        success_ = 1;
        return success_;
    }

    if (!isValidTriangle(p1_, p2_, p3_))
    {
        success_ = 2; 
        return success_;
    }
        

    auto newTriangle = std::make_unique<Triangle>(name_, p1_, p2_, p3_);

    ShapeManager::instance()->addShape(std::move(newTriangle));

    success_ = 0;
    return success_;
}

QString CreateTriangle::getLogMessage() const 
{
    if (success_ == 0) 
    {
        return QString("SUCCESS: Triangle '%1' was created").arg(name_);
    } 
    else if (success_ == 1) 
    {
        return QString("ERROR: Figure with name '%1' already exists").arg(name_);
    }
    else if (success_ == 2) 
    {
        return QString("ERROR: coordinates are the same");
    }
    else
    {
        return QString("ERROR: unknown error");
    }
}