#pragma once
#include <QWidget>

#include "scene.h"

// Рабочая область: превращает события Qt (мышь, клавиатура, resize, paint)
// в вызовы методов Scene. Никакой логики фигур здесь нет.
class Canvas : public QWidget
{
    Q_OBJECT

public:
    explicit Canvas(QWidget* parent = nullptr);

    // Режим «создание фигуры»: клик по полю создаёт фигуру в точке клика
    void setCreateMode(ShapeType type);
    // Режим «выбор»: клик по полю выделяет  фигуры
    void setSelectMode();

    void selectAll();
    void deleteSelected();
    void setColor(const QColor& color);

    bool hasSelection() const { return m_scene.hasSelection(); }
    QColor selectedColor() const { return m_scene.selectedColor(); }
    int selectedCount() const { return m_scene.selectedCount(); }
    int shapeCount() const { return m_scene.shapeCount(); }

signals:
    void changed();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void notifyChanged();

    Scene m_scene;
    bool m_creating = false;
    ShapeType m_createType = ShapeType::Circle;
};
