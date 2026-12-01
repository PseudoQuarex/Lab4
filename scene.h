#pragma once
#include <QColor>
#include <QPoint>
#include <QRect>

#include "shapes.h"
#include "storage.h"

class QPainter;

// Логика редактора. Ничего не знает про окна, события мыши и клавиатуры:
// виджет только вызывает методы этого класса.
class Scene
{
public:
    void setBounds(const QRect& bounds);
    QRect bounds() const { return m_bounds; }

    // Создаёт фигуру с центром в точке center (вписывается в границы области)
    void addShape(ShapeType type, const QPoint& center);
    void draw(QPainter& painter) const;

    // Выделение
    void selectAt(const QPoint& point, bool additive);
    void selectAll();
    void clearSelection();
    int selectedCount() const;
    bool hasSelection() const { return selectedCount() > 0; }
    QColor selectedColor() const;

    // Операции над выделенными фигурами
    void moveSelected(int dx, int dy);
    void resizeSelected(int dw, int dh);
    void setColorOfSelected(const QColor& color);
    void deleteSelected();

    int shapeCount() const { return m_shapes.count(); }

private:
    Storage<Shape> m_shapes;
    QRect m_bounds;
    int m_created = 0;
};
