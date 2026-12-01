#include "scene.h"

#include <QPainter>

namespace {
const QColor Palette[] = {
    QColor(231, 76, 60), QColor(52, 152, 219), QColor(46, 204, 113),
    QColor(241, 196, 15), QColor(155, 89, 182), QColor(230, 126, 34)
};
const int PaletteSize = sizeof(Palette) / sizeof(Palette[0]);
}

void Scene::setBounds(const QRect& bounds)
{
    m_bounds = bounds;
    for (int i = 0; i < m_shapes.count(); ++i)
        m_shapes.get(i)->fitInto(m_bounds);
}

void Scene::addShape(ShapeType type, const QPoint& center)
{
    if (m_bounds.isEmpty())
        return;

    QRect rect(QPoint(0, 0), defaultShapeSize(type));
    rect.moveCenter(center);

    Shape* shape = createShape(type, rect, Palette[m_created % PaletteSize]);
    shape->fitInto(m_bounds);
    ++m_created;

    clearSelection();
    shape->setSelected(true);
    m_shapes.add(shape);
}

void Scene::draw(QPainter& painter) const
{
    for (int i = 0; i < m_shapes.count(); ++i)
        m_shapes.get(i)->draw(painter);
}

void Scene::selectAt(const QPoint& point, bool additive)
{
    // Просматриваем с верхней (нарисованной последней) фигуры
    Shape* hit = nullptr;
    for (int i = m_shapes.count() - 1; i >= 0; --i) {
        if (m_shapes.get(i)->contains(point)) {
            hit = m_shapes.get(i);
            break;
        }
    }

    if (additive) {                     // Ctrl: добавить/убрать из выделения
        if (hit)
            hit->setSelected(!hit->isSelected());
    } else {
        clearSelection();
        if (hit)
            hit->setSelected(true);
    }
}

void Scene::selectAll()
{
    for (int i = 0; i < m_shapes.count(); ++i)
        m_shapes.get(i)->setSelected(true);
}

void Scene::clearSelection()
{
    for (int i = 0; i < m_shapes.count(); ++i)
        m_shapes.get(i)->setSelected(false);
}

int Scene::selectedCount() const
{
    int n = 0;
    for (int i = 0; i < m_shapes.count(); ++i)
        if (m_shapes.get(i)->isSelected())
            ++n;
    return n;
}

QColor Scene::selectedColor() const
{
    for (int i = 0; i < m_shapes.count(); ++i)
        if (m_shapes.get(i)->isSelected())
            return m_shapes.get(i)->color();
    return Qt::white;
}

void Scene::moveSelected(int dx, int dy)
{
    for (int i = 0; i < m_shapes.count(); ++i)
        if (m_shapes.get(i)->isSelected())
            m_shapes.get(i)->move(dx, dy, m_bounds);
}

void Scene::resizeSelected(int dw, int dh)
{
    for (int i = 0; i < m_shapes.count(); ++i)
        if (m_shapes.get(i)->isSelected())
            m_shapes.get(i)->resize(dw, dh, m_bounds);
}

void Scene::setColorOfSelected(const QColor& color)
{
    for (int i = 0; i < m_shapes.count(); ++i)
        if (m_shapes.get(i)->isSelected())
            m_shapes.get(i)->setColor(color);
}

void Scene::deleteSelected()
{
    for (int i = m_shapes.count() - 1; i >= 0; --i)
        if (m_shapes.get(i)->isSelected())
            m_shapes.removeAt(i);
}
