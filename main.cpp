#include "widget.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QToolBar>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Visual Editor"));
    window.resize(800, 600);

    auto* canvas = new Widget;
    window.setCentralWidget(canvas);

    auto* menu = window.menuBar()->addMenu(QStringLiteral("Инструменты"));
    auto* toolbar = window.addToolBar(QStringLiteral("Инструменты"));
    auto* tools = new QActionGroup(&window);
    tools->setExclusive(true);

    const auto addTool = [&](const QString& text, Widget::Tool tool) {
        auto* action = tools->addAction(text);
        action->setCheckable(true);

        menu->addAction(action);
        toolbar->addAction(action);

        QObject::connect(action, &QAction::triggered, canvas, [canvas, tool] {
            canvas->setTool(tool);
        });

        return action;
    };

    addTool(QStringLiteral("Выбор"), Widget::Tool::Select)->setChecked(true);
    addTool(QStringLiteral("Круг"), Widget::Tool::Circle);
    addTool(QStringLiteral("Прямоугольник"), Widget::Tool::Rectangle);

    window.show();
    return app.exec();
}
