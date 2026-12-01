#include "canvas.h"

#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>

namespace {

// На macOS Qt меняет клавиши местами: Command приходит как ControlModifier,
// а физическая Control - как MetaModifier. Принимаем обе.
bool hasCtrl(Qt::KeyboardModifiers modifiers)
{
    return modifiers.testFlag(Qt::ControlModifier) || modifiers.testFlag(Qt::MetaModifier);
}

}

Canvas::Canvas(QWidget* parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(300, 200);
    m_scene.setBounds(rect());
}

void Canvas::setCreateMode(ShapeType type)
{
    m_creating = true;
    m_createType = type;
    setCursor(Qt::CrossCursor);
    setFocus();
}

void Canvas::setSelectMode()
{
    m_creating = false;
    setCursor(Qt::ArrowCursor);
    setFocus();
}

void Canvas::selectAll()
{
    m_scene.selectAll();
    notifyChanged();
}

void Canvas::deleteSelected()
{
    m_scene.deleteSelected();
    notifyChanged();
}

void Canvas::setColor(const QColor& color)
{
    m_scene.setColorOfSelected(color);
    notifyChanged();
}

void Canvas::notifyChanged()
{
    update();
    emit changed();
}

void Canvas::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);
    m_scene.draw(painter);
}

void Canvas::resizeEvent(QResizeEvent* event)
{
    // Фигуры, оказавшиеся за границей после уменьшения окна, возвращаются внутрь
    m_scene.setBounds(QRect(QPoint(0, 0), event->size()));
    notifyChanged();
}

void Canvas::mousePressEvent(QMouseEvent* event)
{
    setFocus();
    if (event->button() != Qt::LeftButton)
        return;

    if (m_creating) {
        m_scene.addShape(m_createType, event->pos());
    } else {
        const bool ctrl = hasCtrl(event->modifiers());
        m_scene.selectAt(event->pos(), ctrl);
    }
    notifyChanged();
}

void Canvas::keyPressEvent(QKeyEvent* event)
{
    const bool shift = event->modifiers().testFlag(Qt::ShiftModifier);
    const bool ctrl = hasCtrl(event->modifiers());
    const int step = ctrl ? 1 : 10;     // Ctrl - точная подстройка на 1 пиксель

    int dx = 0, dy = 0;
    switch (event->key()) {
    case Qt::Key_Left:  dx = -step; break;
    case Qt::Key_Right: dx = step;  break;
    case Qt::Key_Up:    dy = -step; break;
    case Qt::Key_Down:  dy = step;  break;

    case Qt::Key_Plus:
    case Qt::Key_Equal:
        m_scene.resizeSelected(step, step);
        notifyChanged();
        return;
    case Qt::Key_Minus:
        m_scene.resizeSelected(-step, -step);
        notifyChanged();
        return;

    case Qt::Key_Delete:        // Delete (Windows/Linux, fn+Delete на Mac)
    case Qt::Key_Backspace:     // клавиша delete (⌫) на Mac
        m_scene.deleteSelected();
        notifyChanged();
        return;

    case Qt::Key_Escape:
        m_scene.clearSelection();
        notifyChanged();
        return;

    default:
        QWidget::keyPressEvent(event);
        return;
    }

    if (shift)      // Shift + стрелки - изменение размера
        m_scene.resizeSelected(dx, dy);
    else            // стрелки - перемещение
        m_scene.moveSelected(dx, dy);
    notifyChanged();
}
