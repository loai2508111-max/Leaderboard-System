#include "Leaderbord.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Leaderbord window;
    window.show();
    return app.exec();
}
