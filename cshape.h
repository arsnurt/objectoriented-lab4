#ifndef CSHAPE_H
#define CSHAPE_H
#pragma once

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

private:
    bool selected_ = false;

};

#endif // CSHAPE_H
