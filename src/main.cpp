#include <QApplication>
#include "MainWindow.h"
#include "Logger.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    Logger::instance().log("App starting");
    MainWindow w;
    w.show();
    return app.exec();
}
