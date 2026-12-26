#include "widget.h"
#include "ccircle.h"
#include <QPainter>
Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    resize(640,480);
    shapes_.add(std::make_unique<CCircle>(QPointF{120, 100}, 30.0));

}

Widget::~Widget() = default;

void Widget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setPen(Qt::red);
    for (std::size_t i = 0; i < shapes_.size(); ++i) {
        shapes_.at(i)->draw(painter);
    }

}
