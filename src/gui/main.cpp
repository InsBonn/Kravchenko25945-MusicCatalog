#include <QApplication>

#include "main_window.h"

// Runs the Qt program.
int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}
