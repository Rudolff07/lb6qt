#include "mainwindow.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QButtonGroup>
#include <QDebug>

MainWindow::MainWindow()
{
    setWindowTitle("Рисование фигур");
    resize(760,540);
    setStyleSheet(R"(
        QWidget {background:#eaf0f6;color:#193450;font-size:14px;}
        QPushButton {border:none;background:#d8e3ee;border-radius:5px;padding:8px;}
        QPushButton:checked {background:#1b516c;color:white;}
        QPushButton:hover {border:1px solid #456;}
    )");
    auto root = new QVBoxLayout(this);
    auto tools = new QHBoxLayout;
    auto group = new QButtonGroup(this);
    for (auto item : {qMakePair(Tool::Line,QString("Линия")),
                      qMakePair(Tool::Rect,QString("Прямоугольник")),
                      qMakePair(Tool::Ellipse,QString("Эллипс"))}) {
        auto b = new QPushButton(item.second);
        group->addButton(b);
        b->setCheckable(true);
        b->setChecked(item.first==Tool::Line);
        tools->addWidget(b);
        connect(b,&QPushButton::clicked,this,[this,item] {
            canvas->setTool(item.first);
            toolName=item.second;
            refresh();
        });
    }
    tools->addStretch();
    auto clear = new QPushButton("Очистить");
    tools->addWidget(clear);
    root->addLayout(tools);
    auto palette = new QHBoxLayout;
    auto colors = new QButtonGroup(this);
    for (QColor c : {QColor("#000000"),QColor("#e74c3c"),QColor("#2ecc71"),QColor("#3498db")}) {
        auto b = new QPushButton;
        b->setToolTip(c.name());
        b->setAccessibleName(c.name());
        b->setCheckable(true);
        b->setFixedSize(38,26);
        colors->addButton(b);
        b->setChecked(c==color);
        b->setStyleSheet(QString("QPushButton{background:%1;} QPushButton:checked{border:3px solid #99b4cf;}").arg(c.name()));
        palette->addWidget(b);
        connect(b,&QPushButton::clicked,this,[this,c] {
            color=c;
            canvas->setColor(c);
            refresh();
        });
    }
    palette->addStretch();
    aa->setChecked(true);
    palette->addWidget(aa);
    root->addLayout(palette);
    root->addWidget(canvas,1);
    root->addWidget(status);
    connect(clear,&QPushButton::clicked,canvas,&DrawingCanvas::clear);
    connect(aa,&QCheckBox::toggled,canvas,&DrawingCanvas::setAA);
    connect(aa,&QCheckBox::toggled,this,&MainWindow::refresh);
    connect(canvas,&DrawingCanvas::shapesChanged,this,&MainWindow::refresh);
    refresh();
    qDebug()<<"[INIT]" << status->text();
}

void MainWindow::refresh()
{
    status->setText(QString("Инструмент: %1   |   Цвет: %2   |   Фигур: %3   |   AA: %4")
                    .arg(toolName,color.name()).arg(canvas->count()).arg(aa->isChecked()?"вкл":"выкл"));
}
