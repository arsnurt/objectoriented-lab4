#ifndef CCIRCLE_H
#define CCIRCLE_H
#pragma once

#include "cshape.h"

#include <QPainter>
#include <QPointF>

class CCircle : public CShape
{
public:
    CCircle(QPointF center, qreal radius)
        : center_(center), radius_(radius)
    {
    }

    void draw(QPainter& painter) const override
    {
        painter.drawEllipse(center_, radius_, radius_);
    }
    bool contains(const QPointF& point) const override
    {
        const qreal dx = point.x() - center_.x();
        const qreal dy = point.y() - center_.y();

        return dx * dx + dy * dy <= radius_ * radius_;
    }

private:
    QPointF center_;
    qreal radius_;
};

#endif // CCIRCLE_H
