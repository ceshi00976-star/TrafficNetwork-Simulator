#ifndef MYPOINT_H //防止重复包含的保护机制，“如果没有被定义过”
#define MYPOINT_H

#include <QWidget>
#include <QPoint>

class MyPoint
{
public:
    int priority;//优先级

    QString label;//地点

    QPoint p;//坐标点

    MyPoint(int a,QString b,QPoint c);//带参数的构造函数

    MyPoint();//不带参数的构造函数
};

#endif // MYPOINT_H
