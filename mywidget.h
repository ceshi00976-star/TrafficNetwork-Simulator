#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include <QWidget>
#include <QtWidgets>
#include <QPainter>
#include <QPoint>
#include <QVector>
#include<QPolygon>
#include <vector>
#include <QRandomGenerator>
#include "mypoint.h"
#include "myedge.h"
#include <math.h>
#include <random>

namespace Ui {
class myWidget;
}

class myWidget : public QWidget
{
    Q_OBJECT

public:

    myWidget(QWidget *parent = nullptr);

    QPainter painter;//绘制

    QVector<QPoint> points;//点

    QVector<QPair<QPoint, QPoint>> edges;//边

    QVector<MyPoint> Mypoints;//点

    QVector<MyPoint> Mypoints2;//我的收藏点

    QVector<MyEdge> Myedges;//边

    QVector<QString> Mybeizhu;//我的收藏备注

    QVector<QVector<double>>Mymatrix;//静态距离矩阵

    QVector<QVector<int>>matrixPtoE;//不知道是个啥

    QVector<QVector<double>>Mymatrix2;//动态距离矩阵

    void generatepoint();//生成地点

    void updateEdges();//更新车流量函数

    void paintEvent(QPaintEvent *event) override;//绘制事件

    void wheelEvent(QWheelEvent *event) override;//地图放大缩小

    void mouseMoveEvent(QMouseEvent *event)override;//地图拖拽事件

    void mousePressEvent(QMouseEvent *event)override;//鼠标点击地点事件

    int id1 = startTimer(10000);//定时器，每三十秒更新一次当前车流量

    void timerEvent(QTimerEvent* ev)override;

    QVector<QPair<int, int>> primtree;//最小生成树存储


private slots:

    void on_find100_clicked();//找最近100个点

    void on_findshort_clicked();//两点间最短路径

    void on_update_clicked();//更新车流量事件

    void on_collect_clicked();//我的收藏事件

    void on_savebutton_clicked();//保存

private:
    qreal scaleFactor;

    QPointF zoomPoint;

    QPointF lastDragPos;

    QTimer *timer;

    QPoint firstPoint;//第一个点

    QPoint secondPoint;//第二个点

    bool firstPointSet = false;

    bool control100=0;

    bool controlshortest1=0;

    bool controlshortest2=0;

    int firstpointindex=0;//第一个点索引

    int secondpointindex=0;//第二个点索引

    QString xuanze;//100个点选择框

    QString xuanze2;//路径选择框

    QVector<int> getpath1;//静态最短路径

    QVector<int> getpath2;//动态最短路径

    QVector<int> result2;//100个点

private:
    Ui::myWidget *ui;
};

#endif // MYWIDGET_H
