#include "widget.h"
#include "ccircle.h"

#include <QMouseEvent>
#include <QPainter>

Widget::Widget(QWidget* parent)
    : QWidget(parent)
{
    resize(640, 480);
}

Widget::~Widget() = default;

void Widget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }

    shapes_.add(std::make_unique<CCircle>(event->position(), 30.0));
    update();
}

void Widget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setPen(Qt::red);

    for (std::size_t i = 0; i < shapes_.size(); ++i) {
        shapes_.at(i)->draw(painter);
    }
}
