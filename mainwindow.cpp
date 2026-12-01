#include "mainwindow.h"

#include <QActionGroup>
#include <QAction>
#include <QColorDialog>
#include <QIcon>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPainter>
#include <QPixmap>
#include <QPolygonF>
#include <QPen>
#include <QStatusBar>
#include <QToolBar>
#include <memory>

#include "canvas.h"

namespace {

// Иконка кнопки рисуется самой фигурой - отдельные  файлы картинок не нужны
QIcon shapeIcon(ShapeType type)
{
    QPixmap pixmap(32, 32);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    std::unique_ptr<Shape> shape(createShape(type, QRect(2, 2, 28, 28), QColor(70, 130, 200)));
    shape->draw(painter);
    painter.end();
    return QIcon(pixmap);
}

}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    m_canvas = new Canvas(this);
    setCentralWidget(m_canvas);

    createActions();
    createMenus();
    createToolBar();

    m_statusLabel = new QLabel(this);
    statusBar()->addPermanentWidget(m_statusLabel);

    connect(m_canvas, &Canvas::changed, this, &MainWindow::updateState);

    setWindowTitle(tr("Лабораторная работа 4 - Векторный редактор"));
    resize(900, 600);
    updateState();
    m_canvas->setFocus();
}

QAction* MainWindow::createShapeAction(ShapeType type, const QString& text)
{
    QAction* action = new QAction(shapeIcon(type), text, this);
    action->setCheckable(true);
    action->setToolTip(tr("Инструмент «%1»: кликните по полю, чтобы создать фигуру").arg(text.toLower()));
    connect(action, &QAction::triggered, this, [this, type] {
        m_canvas->setCreateMode(type);
    });
    m_shapeActions.append(action);
    return action;
}

QIcon MainWindow::selectIcon() const
{
    QPixmap pixmap(32, 32);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    QPolygonF arrow;
    arrow << QPointF(8, 4) << QPointF(8, 25) << QPointF(13, 20)
          << QPointF(17, 28) << QPointF(21, 26) << QPointF(17, 18) << QPointF(24, 18);
    painter.setPen(QPen(Qt::black, 1.5));
    painter.setBrush(Qt::white);
    painter.drawPolygon(arrow);
    painter.end();
    return QIcon(pixmap);
}

void MainWindow::createActions()
{
    m_selectToolAction = new QAction(selectIcon(), tr("Выбор"), this);
    m_selectToolAction->setCheckable(true);
    m_selectToolAction->setChecked(true);
    m_selectToolAction->setToolTip(tr("Инструмент «выбор»: кликайте по фигурам, чтобы выделять их"));
    connect(m_selectToolAction, &QAction::triggered, this, [this] {
        m_canvas->setSelectMode();
    });

    createShapeAction(ShapeType::Circle,    tr("Круг"));
    createShapeAction(ShapeType::Square,    tr("Квадрат"));
    createShapeAction(ShapeType::Ellipse,   tr("Эллипс"));
    createShapeAction(ShapeType::Rectangle, tr("Прямоугольник"));
    createShapeAction(ShapeType::Triangle,  tr("Треугольник"));
    createShapeAction(ShapeType::Line,      tr("Отрезок"));

    // Инструменты взаимоисключающие: активен ровно один
    QActionGroup* toolGroup = new QActionGroup(this);
    toolGroup->setExclusive(true);
    toolGroup->addAction(m_selectToolAction);
    for (QAction* action : m_shapeActions)
        toolGroup->addAction(action);

    m_exitAction = new QAction(tr("Выход"), this);
    m_exitAction->setShortcut(QKeySequence::Quit);
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);

    m_selectAllAction = new QAction(tr("Выделить всё"), this);
    m_selectAllAction->setShortcut(QKeySequence::SelectAll);
    connect(m_selectAllAction, &QAction::triggered, this, [this] {
        m_canvas->selectAll();
        m_canvas->setFocus();
    });

    m_colorAction = new QAction(tr("Цвет..."), this);
    m_colorAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_K));
    connect(m_colorAction, &QAction::triggered, this, &MainWindow::chooseColor);

    m_deleteAction = new QAction(tr("Удалить"), this);
    // Клавиши Delete / Backspace (на Mac клавиша delete = Backspace) обрабатывает Canvas
    m_deleteAction->setToolTip(tr("Удалить выделенные фигуры (Delete / Backspace)"));
    connect(m_deleteAction, &QAction::triggered, this, [this] {
        m_canvas->deleteSelected();
        m_canvas->setFocus();
    });

    m_helpAction = new QAction(tr("Управление"), this);
    m_helpAction->setShortcut(QKeySequence::HelpContents);
    connect(m_helpAction, &QAction::triggered, this, &MainWindow::showHelp);
}

void MainWindow::createMenus()
{
    QMenu* fileMenu = menuBar()->addMenu(tr("Файл"));
    fileMenu->addAction(m_exitAction);

    QMenu* shapesMenu = menuBar()->addMenu(tr("Инструменты"));
    shapesMenu->addAction(m_selectToolAction);
    shapesMenu->addSeparator();
    for (QAction* action : m_shapeActions)
        shapesMenu->addAction(action);

    QMenu* editMenu = menuBar()->addMenu(tr("Правка"));
    editMenu->addAction(m_selectAllAction);
    editMenu->addAction(m_colorAction);
    editMenu->addAction(m_deleteAction);

    QMenu* helpMenu = menuBar()->addMenu(tr("Справка"));
    helpMenu->addAction(m_helpAction);
}

void MainWindow::createToolBar()
{
    QToolBar* toolBar = addToolBar(tr("Инструменты"));
    toolBar->setMovable(false);
    toolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    toolBar->addAction(m_selectToolAction);
    toolBar->addSeparator();
    for (QAction* action : m_shapeActions)
        toolBar->addAction(action);
    toolBar->addSeparator();
    toolBar->addAction(m_colorAction);
    toolBar->addAction(m_deleteAction);
}

void MainWindow::chooseColor()
{
    if (!m_canvas->hasSelection())
        return;
    // Стандартный диалог выбора цвета
    const QColor color = QColorDialog::getColor(m_canvas->selectedColor(), this, tr("Выбор цвета"));
    if (color.isValid())
        m_canvas->setColor(color);
    m_canvas->setFocus();
}

void MainWindow::showHelp()
{
    QMessageBox::information(this, tr("Управление"),
        tr("Панель инструментов:\n"
           "  «Выбор» - клики выделяют фигуры\n"
           "  Фигура (круг, квадрат...) - клик по полю создаёт её в месте клика\n\n"
           "Мышь (инструмент «Выбор»):\n"
           "  ЛКМ по фигуре - выбрать\n"
           "  Ctrl (на Mac - Command) + ЛКМ - добавить фигуру в выделение / убрать из него\n"
           "  ЛКМ по пустому месту - снять выделение\n\n"
           "Клавиатура:\n"
           "  Стрелки - переместить выбранные фигуры (с Ctrl / Command - на 1 пиксель)\n"
           "  Shift + стрелки - изменить размер (с Ctrl / Command - на 1 пиксель)\n"
           "  + / - - увеличить / уменьшить\n"
           "  Delete или Backspace (на Mac клавиша delete) - удалить\n"
           "  Ctrl+A (Mac: Command+A) - выделить всё\n"
           "  Esc - снять выделение\n"
           "  Ctrl+K (Mac: Command+K) - изменить цвет"));
}

void MainWindow::updateState()
{
    const bool selected = m_canvas->hasSelection();
    m_colorAction->setEnabled(selected);
    m_deleteAction->setEnabled(selected);
    m_statusLabel->setText(tr("Фигур: %1   Выделено: %2")
                               .arg(m_canvas->shapeCount())
                               .arg(m_canvas->selectedCount()));
}
