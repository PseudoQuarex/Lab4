#pragma once
#include <QPolygonF>
#include <QSize>
#include "shape.h"

// Иерархия:
//   Shape
//    |- Ellipse  <- Circle    (круг = эллипс, сохраняющий пропорции)
//    |- Rectangle <- Square   (квадрат = прямоугольник, сохраняющий пропорции)
//    |- Triangle
//    '- Line

class Ellipse : public Shape
{
public:
    using Shape::Shape;
    bool contains(const QPoint& point) const override;

protected:
    void paintShape(QPainter& painter) const override;
};

class Circle : public Ellipse
{
public:
    using Ellipse::Ellipse;

protected:
    bool keepsAspect() const override { return true; }
};

class Rectangle : public Shape
{
public:
    using Shape::Shape;

protected:
    void paintShape(QPainter& painter) const override;
};

class Square : public Rectangle
{
public:
    using Rectangle::Rectangle;

protected:
    bool keepsAspect() const override { return true; }
};

class Triangle : public Shape
{
public:
    using Shape::Shape;
    bool contains(const QPoint& point) const override;

protected:
    void paintShape(QPainter& painter) const override;

private:
    QPolygonF polygon() const;
};

class Line : public Shape
{
public:
    using Shape::Shape;
    bool contains(const QPoint& point) const override;

protected:
    void paintShape(QPainter& painter) const override;
};

// Фабрика  фигур
enum class ShapeType { Circle, Square, Ellipse, Rectangle, Triangle, Line };

Shape* createShape(ShapeType type, const QRect& rect, const QColor& color);
QSize defaultShapeSize(ShapeType type);
