#include "create_square.h"
#include "shape_manager.h"
#include "square.h" 
#include <memory>
#include <cmath>
#include <algorithm>

CreateSquare::CreateSquare(const QString& name, const QPointF& p1, const QPointF& p2)
    : name_(name), p1_(p1), p2_(p2), success(-1)
{
    qreal dx = std::abs(p2_.x() - p1_.x());
    qreal dy = std::abs(p2_.y() - p1_.y());
    if (std::abs(dx - dy) > 1e-6) { 
        throw std::runtime_error("CreateSquare error: sides are not equal"); 
    }
}

CreateSquare::CreateSquare(const QString& name, const QPointF& p1, const QPointF& p2,
                           const QPointF& p3, const QPointF& p4)
    : name_(name), p1_(p1), p2_(p2), p3_(p3), p4_(p4), success(-1)
{}

static double dist(const QPointF& a, const QPointF& b)
{
    return std::hypot(a.x() - b.x(), a.y() - b.y());
}

bool CreateSquare::isSquareAnyOrder(const std::array<QPointF,4>& pts)
{
    std::array<double,6> d;
    int k = 0;

    for(int i=0;i<4;i++)
        for(int j=i+1;j<4;j++)
            d[k++] = dist(pts[i], pts[j]);

    std::sort(d.begin(), d.end());


    if (std::abs(d[0] - d[1]) > 1e-6) return false;
    if (std::abs(d[0] - d[2]) > 1e-6) return false;
    if (std::abs(d[0] - d[3]) > 1e-6) return false;
    if (std::abs(d[4] - d[5]) > 1e-6) return false;


    if (std::abs(d[4]*d[4] - 2*d[0]*d[0]) > 1e-6) return false;

    return true;
}


static std::array<QPointF, 4> sortSquarePoints(const std::array<QPointF,4>& pts)
{
    double cx = 0, cy = 0;
    for (auto& p : pts) { cx += p.x(); cy += p.y(); }
    cx /= 4.0;
    cy /= 4.0;

    std::array<QPointF,4> sorted = pts;

    std::sort(sorted.begin(), sorted.end(),
        [cx, cy](const QPointF& a, const QPointF& b){
            double angleA = std::atan2(a.y() - cy, a.x() - cx);
            double angleB = std::atan2(b.y() - cy, b.x() - cx);
            return angleA < angleB;
        });

    return sorted;
}


int CreateSquare::execute() 
{

    if (ShapeManager::instance()->findShapeByName(name_) != nullptr) 
    {
        success = 1;
        return success;
    }

    std::unique_ptr<Square> newSquare;


    if (p3_.isNull() && p4_.isNull())
    {
        if (p1_ == p2_)
        {
            success = 2; 
            return success;
        }


        QPointF p3(p1_.x(), p2_.y());
        QPointF p4(p2_.x(), p1_.y());


        std::array<QPointF,4> pts = {p1_, p3, p2_, p4};
        pts = sortSquarePoints(pts);

        newSquare = std::make_unique<Square>(name_, pts[0], pts[1], pts[2], pts[3]);
        ShapeManager::instance()->addShape(std::move(newSquare));

        success = 0;
        return 0;
    }


    std::array<QPointF,4> pts = {p1_, p2_, p3_, p4_};

    if (!isSquareAnyOrder(pts))
    {
        success = 2; 
        return 2;
    }


    pts = sortSquarePoints(pts);

    newSquare = std::make_unique<Square>(name_, pts[0], pts[1], pts[2], pts[3]);
    ShapeManager::instance()->addShape(std::move(newSquare));

    success = 0;
    return 0;
}


QString CreateSquare::getLogMessage() const 
{
    if (success == 0) 
    {
        return QString("SUCCESS: Square with name '%1' was created").arg(name_);
    }
    else  if (success == 1)
    {
        return QString("ERROR: Figure with name '%1' already exists").arg(name_);
    }
    else  if (success == 2)
    {
        return QString("ERROR: the coordinates do not form a square");
    }
    else
    {
        return QString("ERROR: unknown error");
    }
}
