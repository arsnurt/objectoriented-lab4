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

    const QPointF click = event->position();
    CShape* hit = nullptr;

    for (std::size_t n = shapes_.size(); n > 0; --n) {
        CShape* figure = shapes_.at(n - 1).get();
        if (figure->contains(click)) {
            hit = figure;
            break;
        }
    }

    if (event->modifiers().testFlag(Qt::ControlModifier)) {
        if (hit) {
            hit->setSelected(!hit->isSelected());
            update();
        }
        return;
    }

    for (std::size_t i = 0; i < shapes_.size(); ++i) {
        auto& figure = shapes_.at(i);
        figure->setSelected(figure.get() == hit);
    }

    if (!hit) {
        shapes_.add(std::make_unique<CCircle>(click, 30.0));
    }

    update();

}

void Widget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);

    for (std::size_t i = 0; i < shapes_.size(); ++i) {
        const auto& figure = shapes_.at(i);
        painter.setPen(figure->isSelected() ? Qt::blue : Qt::red);
        figure->draw(painter);
    }
}

