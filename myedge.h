#ifndef MYEDGE_H
#define MYEDGE_H
#include <mypoint.h>
#include<math.h>
#include <QTime>
#include <QWidget>
#include<QDebug>


class MyEdge
{
public:
    int priority;//优先级

    int v;//最大车容量

    int n;//现有车容量

    double l;//道路长度

    double crowdedness;//拥挤程度

    QPair<QPoint, QPoint> p;//起点终点

    double time;//车流量衡量

    int a=0;//起点索引

    int b=0;//终点索引

    bool MST=0;//是否构成生成树边集

    MyEdge(int a,QPair<QPoint, QPoint> b);

    MyEdge();

    void uptime();//更新路况

    bool relation=0;
};

#endif // MYEDGE_H
