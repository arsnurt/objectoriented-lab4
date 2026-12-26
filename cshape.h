#ifndef CSHAPE_H
#define CSHAPE_H
#pragma once
#include <QRectF>
class QPainter;
class QPointF;

class CShape
{
public:
    virtual ~CShape() = default;
    virtual void draw(QPainter& painter) const = 0;
    virtual bool contains(const QPointF& point) const = 0;

    bool isSelected() const { return selected_; }
    void setSelected(bool selected) { selected_ = selected; }
    const QRectF& bounds() const { return bounds_; }

    static bool fitsInside(const QRectF& candidate, const QRectF& workspace)
    {
        const QRectF inner = workspace.adjusted(1.0, 1.0, -1.0, -1.0);
        return candidate.isValid() && inner.isValid()
               && inner.contains(candidate);
    }

protected:
    explicit CShape(const QRectF& bounds) : bounds_(bounds) {}


private:
    bool selected_ = false;
    QRectF bounds_;
};

#endif // CSHAPE_H
