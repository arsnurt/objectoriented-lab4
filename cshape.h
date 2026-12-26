#ifndef CSHAPE_H
#define CSHAPE_H
#pragma once

class QPainter;

class CShape
{
public:
    virtual ~CShape() = default;
    virtual void draw(QPainter& painter) const = 0;
};

#endif // CSHAPE_H
