#include "shape_manager.h"
#include <QDebug>
#include <algorithm>
#include <QPainter>

ShapeManager* ShapeManager::instance()
{
    static ShapeManager instance;
    return &instance;
}


void ShapeManager::addShape(std::unique_ptr<Shape> shape)
{
    if (shape) {
        m_shapes.push_back(std::move(shape)); 
        qDebug() << "Shape added. Total shapes:" << m_shapes.size();
    }
}

void ShapeManager::drawAll(QPainter& painter) const
{
    for (const auto& shape : m_shapes) 
    
        shape->draw(painter); 
}


void ShapeManager::clearShapes()
{
    m_shapes.clear();
    qDebug() << "All shapes cleared";
}

QString ShapeManager::listShapes() const
{
    QString result;
    if (m_shapes.empty()) { 
        return "No shapes currently in the system.";
    }
    
    for (size_t i = 0; i < m_shapes.size(); ++i) 
    {
        result += QString("%1. %2\n").arg(static_cast<int>(i) + 1).arg(m_shapes[i]->getName()); 
    }
    return result.trimmed();
}

Shape* ShapeManager::findShapeByName(const QString& name) const
{
    for (const auto& shape : m_shapes) 
    {
        if (shape->getName() == name) 
        {
            return shape.get();
        }
    }
    return nullptr; 
}


const std::vector<std::unique_ptr<Shape>>& ShapeManager::getAllShapes() const
{
    return m_shapes;
}