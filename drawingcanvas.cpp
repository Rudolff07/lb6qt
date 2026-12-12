#include "drawingcanvas.h"
#include <QDebug>
#include <QMouseEvent>
#include <QPainter>

DrawingCanvas::DrawingCanvas(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(480,360);
    setCursor(Qt::CrossCursor);
    qDebug() << "[CREATE] DrawingCanvas";
}

void DrawingCanvas::drawShape(QPainter &p,const Shape &shape)
{
    p.setPen(QPen(shape.penColor,shape.penWidth));
    p.setBrush(QBrush(shape.fillColor));
    const auto rect = QRect(shape.start,shape.end).normalized();
    switch (shape.tool) {
    case Tool::Line: p.drawLine(shape.start,shape.end); break;
    case Tool::Rect: p.drawRect(rect); break;
    case Tool::Ellipse: p.drawEllipse(rect); break;
    }
}

void DrawingCanvas::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(),Qt::white);
    p.setRenderHint(QPainter::Antialiasing,aa);
    for (const auto &shape : shapes) drawShape(p,shape);
    if (drawing) drawShape(p,current);
    qDebug() << "[PAINT] фигур:" << count() << (drawing ? "+ резина" : "") << "AA:" << aa;
}

void DrawingCanvas::mousePressEvent(QMouseEvent *e)
{
    if (e->button()!=Qt::LeftButton) return;
    drawing=true;
    current.start=current.end=e->position().toPoint();
    // Стиль фиксируется в момент начала жеста.
    current.tool=tool;
    current.penColor=current.fillColor=color;
    current.fillColor.setAlpha(tool==Tool::Line ? 0 : 60);
    qDebug() << "[MOUSE] press" << current.start;
    update();
}

void DrawingCanvas::mouseMoveEvent(QMouseEvent *e)
{
    if (!drawing) return;
    current.end=e->position().toPoint();
    update();
}

void DrawingCanvas::mouseReleaseEvent(QMouseEvent *e)
{
    if (!drawing || e->button()!=Qt::LeftButton) return;
    current.end=e->position().toPoint();
    drawing=false;
    shapes.append(current);
    qDebug() << "[MOUSE] release" << current.end << "фигур:" << count();
    emit shapesChanged(count());
    update();
}

void DrawingCanvas::clear()
{
    drawing=false;
    shapes.clear();
    emit shapesChanged(0);
    qDebug() << "[CLEAR]";
    update();
}

void DrawingCanvas::setAA(bool value)
{
    aa=value;
    qDebug() << "[AA]" << aa;
    update();
}
