#include "myedge.h"

MyEdge::MyEdge(int a, QPair<QPoint, QPoint> b)
{
    priority=a;
    p=b;
    v=priority*5;//给不同的道路贴上不同的代价标签
    l=sqrt((b.first.x()-b.second.x())*(b.first.x()-b.second.x())+(b.first.y()-b.second.y())*(b.first.y()-b.second.y()));

}

MyEdge::MyEdge(){

}

//车流量更新
void MyEdge::uptime()
{
    if(n<=v) time=l;
    else time=l*(2.7*n/v+1);//拥堵惩罚
}

