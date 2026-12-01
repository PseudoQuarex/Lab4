#pragma once
#include <QColor>
#include <QRect>

class QPainter;

// Базовый класс всех фигур.
// Вся общая функциональность (положение, размер, цвет, выделение,
// контроль выхода за границы) находится здесь и не дублируется в наследниках.
// Наследники определяют только: как себя нарисовать, как проверить попадание
// точки и должна ли фигура сохранять пропорции.
class Shape
{
public:
    static constexpr int MinSize = 10;

    explicit Shape(const QRect& rect, const QColor& color = Qt::blue);
    virtual ~Shape() = default;

    // Рисует фигуру и, если она выделена, рамку выделения
    void draw(QPainter& painter) const;

    // Попадает ли точка в фигуру (решает сама фигура)
    virtual bool contains(const QPoint& point) const;

    // Манипуляции: единственное место, где проверяется выход за границы
    void move(int dx, int dy, const QRect& bounds);
    void resize(int dw, int dh, const QRect& bounds);
    void fitInto(const QRect& bounds);

    void setColor(const QColor& color) { m_color = color; }
    QColor color() const { return m_color; }

    void setSelected(bool selected) { m_selected = selected; }
    bool isSelected() const { return m_selected; }

protected:
    virtual void paintShape(QPainter& painter) const = 0;
    virtual bool keepsAspect() const { return false; }

    const QRect& rect() const { return m_rect; }

private:
    QRect m_rect;
    QColor m_color;
    bool m_selected = false;
};
