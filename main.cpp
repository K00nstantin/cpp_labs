#include <QApplication>
#include "mainwindow.h"
#include "student.h"

std::vector<Student> students; 

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}