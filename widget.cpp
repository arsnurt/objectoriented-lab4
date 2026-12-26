#include "widget.h"
#include "ccircle.h"
#include <QPainter>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    resize(640,480);
}

Widget::~Widget() = default;

void Widget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setPen(Qt::red);

    const CCircle circle{QPointF{120, 100}, 30.0};
    const CShape& shape = circle;
    shape.draw(painter);
}
