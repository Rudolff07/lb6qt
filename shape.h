#pragma once
#include <QColor>
#include <QPoint>

enum class Tool { Line, Rect, Ellipse };
struct Shape {
    Tool tool = Tool::Line;
    QPoint start, end;
    QColor penColor = Qt::black, fillColor = Qt::transparent;
    int penWidth = 2;
};
