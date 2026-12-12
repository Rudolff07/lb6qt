#pragma once
#include "shape.h"
#include <QWidget>
#include <QVector>

class DrawingCanvas : public QWidget {
    Q_OBJECT
public:
    explicit DrawingCanvas(QWidget *parent=nullptr);
    void setTool(Tool value) { tool=value; }
    void setColor(const QColor &value) { color=value; }
    int count() const { return shapes.size(); }
public slots:
    void clear();
    void setAA(bool value);
signals:
    void shapesChanged(int count);
protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *) override;
    void mouseMoveEvent(QMouseEvent *) override;
    void mouseReleaseEvent(QMouseEvent *) override;
private:
    static void drawShape(QPainter &,const Shape &);
    QVector<Shape> shapes;
    Shape current;
    Tool tool = Tool::Line;
    QColor color = Qt::black;
    bool drawing = false;
    bool aa = true;
};
