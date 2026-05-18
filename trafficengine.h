#ifndef TRAFFICENGINE_H
#define TRAFFICENGINE_H

#include <QVector>
#include <QPoint>
#include <QPair>
#include <QString>
#include "mypoint.h"
#include "myedge.h"

// ==========================================
// 核心修改：定义邻居结构体，用于邻接表
// ==========================================
struct Neighbor {
    int targetPoint; // 目标点的索引
    int edgeIndex;   // 这条边在 Myedges 里的索引
};

class TrafficEngine
{
public:
    TrafficEngine();

    // 基础点边数据
    QVector<QPoint> points;
    QVector<QPair<QPoint, QPoint>> edges;
    QVector<MyPoint> Mypoints;
    QVector<MyEdge> Myedges;

    // ==========================================
    // 核心优化：这里就是报错的原因！
    // 我们用这一个轻量级的 adjList，替代了原来那三个 1.6G 的矩阵
    // ==========================================
    QVector<QVector<Neighbor>> adjList;

    // 业务数据
    QVector<MyPoint> Mypoints2;
    QVector<QString> Mybeizhu;

    // 核心算法与功能声明
    void generatepoint(int width, int height);
    void updateEdges();
    QVector<int> GetClosestPoints(QPoint Now_p);
    double Getclosest(QPoint Now_p, QString name);
    QVector<int> primMST();
    QVector<int> dijkstra2(int start, int end, int mode = 0);
};

#endif // TRAFFICENGINE_H