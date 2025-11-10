#pragma once

#include "shape.h" 
#include <vector> 
#include <QString>
#include <memory> 
#include <QPainter>

class ShapeManager 
{
public:
    static ShapeManager* instance(); 

    void addShape(std::unique_ptr<Shape> shape); 

    void drawAll(QPainter& painter) const;
    void clearShapes();
    QString listShapes() const;

    Shape* findShapeByName(const QString& name) const; 

    const std::vector<std::unique_ptr<Shape>>& getAllShapes() const;
    
private:
    ShapeManager() = default;
    ~ShapeManager() = default;  
    ShapeManager(const ShapeManager&) = delete;
    ShapeManager& operator=(const ShapeManager&) = delete;

    std::vector<std::unique_ptr<Shape>> m_shapes; 
};