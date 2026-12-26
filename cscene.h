#ifndef CSCENE_H
#define CSCENE_H
#pragma once

#include "cshape.h"
#include "cstorage.h"

#include <cstddef>
#include <memory>
#include <utility>
#include <QSize>
#include <QtMath>
#include <algorithm>

class CScene
{
public:
    void add(std::unique_ptr<CShape> shape, const QRectF& workspace)
    {
        if (CShape::fitsInside(shape->bounds(), workspace)) {
            shapes_.add(std::move(shape));
        }
    }

    std::size_t size() const { return shapes_.size(); }

    const CShape& at(std::size_t index) const
    {
        return *shapes_.at(index);
    }

    void selectAt(const QPointF& point, bool extendSelection)
    {
        CShape* hit = findTopmost(point);

        if (extendSelection) {
            if (hit) {
                hit->setSelected(!hit->isSelected());
            }
            return;
        }

        for (std::size_t i = 0; i < shapes_.size(); ++i) {
            auto& shape = shapes_.at(i);
            shape->setSelected(shape.get() == hit);
        }
    }

    void removeSelected()
    {
        shapes_.removeIf([](const auto& shape) {
            return shape->isSelected();
        });
    }

    QSize minimumCanvasSize() const
    {
        qreal right = 0.0;
        qreal bottom = 0.0;

        for (std::size_t i = 0; i < size(); ++i) {
            const QRectF bounds = CShape::withOutlineMargin(at(i).bounds());
            right = std::max(right, bounds.right());
            bottom = std::max(bottom, bounds.bottom());
        }

        return QSize{qCeil(right), qCeil(bottom)};
    }

    bool moveSelected(const QPointF& delta, const QRectF& workspace)
    {
        bool hasSelection = false;

        for (std::size_t i = 0; i < size(); ++i) {
            const CShape& shape = at(i);
            if (!shape.isSelected()) {
                continue;
            }

            hasSelection = true;
            const QRectF candidate = shape.bounds().translated(delta);
            if (!CShape::fitsInside(candidate, workspace)) {
                return false;
            }
        }

        if (!hasSelection) {
            return false;
        }

        for (std::size_t i = 0; i < size(); ++i) {
            auto& shape = shapes_.at(i);
            if (shape->isSelected()) {
                shape->translate(delta);
            }
        }

        return true;
    }

private:
    CShape* findTopmost(const QPointF& point)
    {
        for (std::size_t n = shapes_.size(); n > 0; --n) {
            CShape* shape = shapes_.at(n - 1).get();
            if (shape->contains(point)) {
                return shape;
            }
        }
        return nullptr;
    }

    CStorage<std::unique_ptr<CShape>> shapes_;
};

#endif // CSCENE_H
