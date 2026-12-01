#pragma once
#include <QMainWindow>

#include "shapes.h"

class Canvas;
class QAction;
class QIcon;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void chooseColor();
    void showHelp();
    void updateState();

private:

    void createActions();
    void createMenus();
    void createToolBar();
    QAction* createShapeAction(ShapeType type, const QString& text);
    QIcon selectIcon() const;

    Canvas* m_canvas = nullptr;
    QLabel* m_statusLabel = nullptr;

    QList<QAction*> m_shapeActions;
    QAction* m_selectToolAction = nullptr;
    QAction* m_exitAction = nullptr;
    QAction* m_selectAllAction = nullptr;
    QAction* m_colorAction = nullptr;
    QAction* m_deleteAction = nullptr;
    QAction* m_helpAction = nullptr;
};
