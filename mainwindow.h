#pragma once
#include "drawingcanvas.h"
#include <QLabel>
#include <QCheckBox>

class MainWindow : public QWidget {
    Q_OBJECT
public:
    MainWindow();
private:
    void refresh();
    DrawingCanvas *canvas = new DrawingCanvas;
    QCheckBox *aa = new QCheckBox("Сглаживание");
    QLabel *status = new QLabel;
    QString toolName = "Линия";
    QColor color = Qt::black;
};
