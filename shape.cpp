#include "shape.h"

#include <QPainter>
#include <QPen>
#include <algorithm>

namespace {

// Положение по одной оси так,  чтобы фигура целиком лежала в границах
int clampPos(int value, int boundsStart, int boundsSize, int size)
{
    int maxPos = boundsStart + boundsSize - size;
    if (maxPos < boundsStart)
        maxPos = boundsStart;
    return std::min(std::max(value, boundsStart), maxPos);
}

}

Shape::Shape(const QRect& rect, const QColor& color)
    : m_rect(rect), m_color(color)
{
}

void Shape::draw(QPainter& painter) const
{
    painter.save();
    painter.setPen(QPen(m_color.darker(160), 2));
    painter.setBrush(m_color);
    paintShape(painter);

    if (m_selected) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(Qt::white, 1, Qt::SolidLine));
        painter.drawRect(m_rect.adjusted(0, 0, -1, -1));
        painter.setPen(QPen(Qt::black, 1, Qt::DashLine));
        painter.drawRect(m_rect.adjusted(0, 0, -1, -1));
    }
    painter.restore();
}

bool Shape::contains(const QPoint& point) const
{
    return m_rect.contains(point);
}

void Shape::move(int dx, int dy, const QRect& bounds)
{
    const int x = clampPos(m_rect.x() + dx, bounds.x(), bounds.width(), m_rect.width());
    const int y = clampPos(m_rect.y() + dy, bounds.y(), bounds.height(), m_rect.height());
    m_rect.moveTo(x, y);
}

void Shape::resize(int dw, int dh, const QRect& bounds)
{
    // Левый верхний угол остаётся на месте, максимальный размер ограничен границами
    const int maxW = std::max(MinSize, bounds.x() + bounds.width() - m_rect.x());
    const int maxH = std::max(MinSize, bounds.y() + bounds.height() - m_rect.y());

    int w, h;
    if (keepsAspect()) {
        const int delta = (dw != 0) ? dw : dh;
        const int maxS = std::min(maxW, maxH);
        w = h = std::min(std::max(m_rect.width() + delta, MinSize), maxS);
    } else {
        w = std::min(std::max(m_rect.width() + dw, MinSize), maxW);
        h = std::min(std::max(m_rect.height() + dh, MinSize), maxH);
    }
    m_rect.setSize(QSize(w, h));
}

void Shape::fitInto(const QRect& bounds)
{
    int w = std::min(m_rect.width(), bounds.width());
    int h = std::min(m_rect.height(), bounds.height());
    if (keepsAspect())
        w = h = std::min(w, h);
    m_rect.setSize(QSize(w, h));
    move(0, 0, bounds);
}
