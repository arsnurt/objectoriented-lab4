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
    void translate(const QPointF& delta)
    {
        bounds_.translate(delta);
    }


    static QRectF withOutlineMargin(const QRectF& bounds)
    {
        constexpr qreal margin = 1.0;
        return bounds.adjusted(-margin, -margin, margin, margin);
    }

    static bool fitsInside(const QRectF& candidate, const QRectF& workspace)
    {
        return candidate.isValid() && workspace.isValid()
        && workspace.contains(withOutlineMargin(candidate));
    }


protected:
    explicit CShape(const QRectF& bounds) : bounds_(bounds) {}


private:
    bool selected_ = false;
    QRectF bounds_;
};

#endif // CSHAPE_H
