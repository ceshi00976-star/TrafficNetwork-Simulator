#include "mainwindow.h"
#include "mywidget.h"
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include<QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QString qss;
    QFile file(":/QSS/dark.qss");
    file.open(QFile::ReadOnly);
    qss=file.readAll();
    file.close();
    a.setStyleSheet(qss);
    myWidget widget;
    widget.show();
    return a.exec();
}
