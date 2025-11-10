#include "create_rectangle.h"
#include "shape_manager.h"
#include "rectangle.h"
#include <memory>
#include <cmath>

CreateRectangle::CreateRectangle(const QString& name, const QPointF& p1, const QPointF& p2, const QPointF& p3, const QPointF& p4)
    : name_(name), p1_(p1), p2_(p2), p3_(p3), p4_(p4), success(-1)
{

}

CreateRectangle::CreateRectangle(const QString& name, const QPointF& p1, const QPointF& p2)
    : name_(name), p1_(p1), p2_(p2), success(-1)
{

}

bool CreateRectangle::isRectangleAnyOrder(const std::array<QPointF,4>& pts)
{
    std::array<double,6> dists;
    int k=0;
    for(int i=0;i<4;i++)
        for(int j=i+1;j<4;j++)
            dists[k++] = std::hypot(pts[i].x()-pts[j].x(), pts[i].y()-pts[j].y());
    std::sort(dists.begin(), dists.end());


    if (std::abs(dists[4]-dists[5])>1e-6) return false;

 
    if (std::abs(dists[0]-dists[1])>1e-6) return false; 
    if (std::abs(dists[2]-dists[3])>1e-6) return false; 

    if (std::abs(dists[4]*dists[4] - (dists[0]*dists[0] + dists[2]*dists[2])) > 1e-6)
        return false;

    return true;
}

std::array<QPointF,4> orderRectanglePoints(const std::array<QPointF,4>& pts)
{
    QPointF topLeft, topRight, bottomLeft, bottomRight;


    topLeft = pts[0];
    for(const auto& p : pts)
        if(p.y() < topLeft.y() || (p.y() == topLeft.y() && p.x() < topLeft.x()))
            topLeft = p;


    for(const auto& p : pts)
    {
        if(p != topLeft)
        {
            if(p.x() > topLeft.x() && p.y() <= topLeft.y()) topRight = p;
            if(p.x() <= topLeft.x() && p.y() > topLeft.y()) bottomLeft = p;
            if(p.x() > topLeft.x() && p.y() > topLeft.y()) bottomRight = p;
        }
    }

    return {topLeft, topRight, bottomRight, bottomLeft};
}

int CreateRectangle::execute()
{
    if (ShapeManager::instance()->findShapeByName(name_) != nullptr) 
    {
        success = 1;
        return success;
    }

    std::unique_ptr<Rectangle> newRectangle;


    if (p3_.isNull() && p4_.isNull()) 
    {
        if (p1_ == p2_) 
        {
            success = 2;
            return success;
        }
        newRectangle = std::make_unique<Rectangle>(name_, p1_, p2_);
    } 
    else 
    {
        std::array<QPointF, 4> points = {p1_, p2_, p3_, p4_};
        if (!isRectangleAnyOrder(points))
        {
            success = 3;
            return success;
        }
        auto orderedPoints = orderRectanglePoints(points);
        newRectangle = std::make_unique<Rectangle>(
    name_,
    orderedPoints[0],
    orderedPoints[1],
    orderedPoints[2],
    orderedPoints[3]
        )   ;
    }

    ShapeManager::instance()->addShape(std::move(newRectangle));

    success = 0;
    return success;
}

QString CreateRectangle::getLogMessage() const 
{
    if (success == 0) 
    {
        return QString("SUCCESS: Rectangle '%1' was created").arg(name_);
    } 
    else if (success == 1) 
    {
        return QString("ERROR: Figure with name '%1' already exists").arg(name_);
    }
    else if (success == 2) 
    {
        return QString("ERROR: Two coordinates are the same");
    }
    else if (success == 3) 
    {
        return QString("ERROR: the coordinates do not form a rectangle");
    }
    else
    {
        return QString("ERROR: unknown error");
    }
}