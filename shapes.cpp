#include "shapes.h"

#include <QPainter>
#include <QPen>
#include <QPointF>
#include <algorithm>

// ----------- Ellipse -----------
void Ellipse::paintShape(QPainter& painter) const
{
    painter.drawEllipse(rect().adjusted(1, 1, -1, -1));
}

bool Ellipse::contains(const QPoint& point) const
{
    const QRectF r(rect());
    const double a = r.width() / 2.0;
    const double b = r.height() / 2.0;
    if (a <= 0 || b <= 0)
        return false;
    const double nx = (point.x() - r.center().x()) / a;
    const double ny = (point.y() - r.center().y()) / b;
    return nx * nx + ny * ny <= 1.0;
}

// ---------- Rectangle ----------
void Rectangle::paintShape(QPainter& painter) const
{
    painter.drawRect(rect().adjusted(1, 1, -1, -1));
}

// ---------- Triangle ----------
QPolygonF Triangle::polygon() const
{
    const QRectF r = QRectF(rect()).adjusted(1, 1, -1, -1);
    QPolygonF poly;
    poly << QPointF(r.center().x(), r.top())
         << QPointF(r.left(), r.bottom())
         << QPointF(r.right(), r.bottom());
    return poly;
}

void Triangle::paintShape(QPainter& painter) const
{
    painter.drawPolygon(polygon());
}

bool Triangle::contains(const QPoint& point) const
{
    return polygon().containsPoint(QPointF(point), Qt::OddEvenFill);
}

// ---------- Line ----------
namespace {
const double LineHitTolerance = 6.0;
}

void Line::paintShape(QPainter& painter) const
{
    painter.setPen(QPen(color(), 4, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(rect().left() + 2, rect().top() + 2),
                     QPointF(rect().right() - 2, rect().bottom() - 2));
}

bool Line::contains(const QPoint& point) const
{
    const QPointF a(rect().left() + 2, rect().top() + 2);
    const QPointF b(rect().right() - 2, rect().bottom() - 2);
    const QPointF ab = b - a;
    const QPointF ap = QPointF(point) - a;
    const double len2 = ab.x() * ab.x() + ab.y() * ab.y();
    double t = 0.0;
    if (len2 > 0.0)
        t = std::min(1.0, std::max(0.0, (ap.x() * ab.x() + ap.y() * ab.y()) / len2));
    const QPointF closest = a + ab * t;
    const QPointF d = QPointF(point) - closest;
    return d.x() * d.x() + d.y() * d.y() <= LineHitTolerance * LineHitTolerance;
}

// ---------- Фабрика ----------
Shape* createShape(ShapeType type, const QRect& rect, const QColor& color)
{
    switch (type) {
    case ShapeType::Circle:    return new Circle(rect, color);
    case ShapeType::Square:    return new Square(rect, color);
    case ShapeType::Ellipse:   return new Ellipse(rect, color);
    case ShapeType::Rectangle: return new Rectangle(rect, color);
    case ShapeType::Triangle:  return new Triangle(rect, color);
    case ShapeType::Line:      return new Line(rect, color);
    }
    return nullptr;
}

QSize defaultShapeSize(ShapeType type)
{
    switch (type) {
    case ShapeType::Ellipse:
    case ShapeType::Rectangle:
    case ShapeType::Line:
        return QSize(120, 70);
    default:
        return QSize(80, 80);
    }
}
