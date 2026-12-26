#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include "cshape.h"
#include "cstorage.h"

#include <memory>

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    enum class Tool { Select, Circle, Rectangle };

    void setTool(Tool tool) { tool_ = tool; }

    ~Widget() override;
protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;


private:
    CStorage<std::unique_ptr<CShape>> shapes_;
    Tool tool_ = Tool::Select;


};
#endif // WIDGET_H
