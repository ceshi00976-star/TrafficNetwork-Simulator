#ifndef FUNCTION_H
#define FUNCTION_H
#pragma once
#endif // FUNCTION_H

#include"mywidget.h"
#include <queue>
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <functional>
#include <limits>
using namespace std;



double distance(QPoint p1, QPoint p2);

QVector<int> GetClosestPoints(QVector<MyPoint>& mypoint,QPoint Now_p);

QVector<int> primMST(const QVector<QVector<double>>& Mymatrix,QVector<MyEdge>& Myedges,const QVector<QVector<int>>& martixptoe);

QVector<int> dijkstra(const QVector<QVector<double>>& graph, int start,int end, QVector<QVector<int>>& path,QVector<MyPoint> Mypoints);

void getPath(const QVector<QVector<int>>& path, QVector<int>& getpath,int start, int end);

void givepriority(QVector<MyPoint>& mypoint);

void giveedgepriority(QVector<MyPoint>& mypoint,QVector<MyEdge>& myedge);

bool gg(QPoint x,QPoint y,QPoint z);

bool exist(int loc,int x,int y);

int poissonRandom(double expected);

QPolygonF calculateStarPoints(const QPointF& center, qreal radius);

QVector<int> dijkstra2(const QVector<QVector<double>>& graph, int start, int end);

QVector<QPair<int, int>> prim2(const QVector<QVector<double>>& graph);

double Getclosest(QVector<MyPoint>& mypoint,QPoint Now_p,QString name);

struct Point
{
    int x;
    int y;
    Point(int _x, int _y) : x(_x), y(_y) {}
};

// 定义比较器，用于优先队列中点的排序
struct CompareDistance
{
    bool operator()(const QPair<double, Point>& p1, const QPair<double, Point>& p2)
    {
        // 按距离升序排序
        return p1.first > p2.first;
    }
};

QVector<QPair<Point, Point> > prim3(const QVector<QVector<double>>& distanceMatrix);
