#ifndef BUILD_H
#define BUILD_H



#include <QWidget>
#include <QtWidgets>
#include <QPainter>
#include <QPoint>
#include <QVector>
#include <vector>
#include <QRandomGenerator>
#include "mypoint.h"
#include "myedge.h"
#include <math.h>
#include <random>


class myWidget : public QWidget{
public:
    myWidget(QWidget *parent = nullptr);

    QPainter painter;

    QVector<QPoint> points;//点

    QVector<QPair<QPoint, QPoint>> edges;//边

    QVector<MyPoint> Mypoints;//点

    QVector<MyEdge> Myedges;//边

    QVector<QVector<double>>Mymatrix;

    QVector<QVector<int>>matrixPtoE;

    void generatepoint();

    void updateEdges();

    void paintEvent(QPaintEvent *event) override;

    void wheelEvent(QWheelEvent *event) override;

    void mouseMoveEvent(QMouseEvent *event)override;

    void mouseReleaseEvent(QMouseEvent *event)override;

    int id1 = startTimer(5000);//定时器，每三十秒更新一次当前车流量

    void timerEvent(QTimerEvent* ev)override;



private:
    qreal scaleFactor;

    QPointF zoomPoint;

    QPointF lastDragPos;

    QTimer *timer;
};



#endif // BUILD_H
