#ifndef CRECTANGLE_H
#define CRECTANGLE_H
#pragma once

#include "cshape.h"

#include <QPainter>
#include <QPointF>
#include <QRectF>

class CRectangle : public CShape
{
public:
    CRectangle(const QPointF& center, qreal width, qreal height)
        : rect_(center.x() - width / 2.0,
                center.y() - height / 2.0,
                width, height)
    {
    }

    void draw(QPainter& painter) const override
    {
        painter.drawRect(rect_);
    }

    bool contains(const QPointF& point) const override
    {
        return rect_.contains(point);
    }

private:
    QRectF rect_;
};

#endif // CRECTANGLE_H
