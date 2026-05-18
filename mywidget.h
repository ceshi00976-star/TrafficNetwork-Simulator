#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPoint>
#include <QVector>
#include <QTimerEvent>
#include "TrafficEngine.h" // 1. 引入新建立的后端引擎

namespace Ui {
class myWidget;
}

class myWidget : public QWidget
{
    Q_OBJECT

public:
    myWidget(QWidget *parent = nullptr);
    ~myWidget(); // 建议加上析构函数

    // 前端绘图和事件处理器
    QPainter painter;
    void paintEvent(QPaintEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void timerEvent(QTimerEvent* ev) override;

    int id1; // 定时器ID

private slots:
    // 按钮交互界面槽
    void on_find100_clicked();
    void on_findshort_clicked();
    void on_update_clicked();
    void on_collect_clicked();
    void on_savebutton_clicked();

private:
    // 用户交互状态缓存
    qreal scaleFactor;
    QPointF zoomPoint;
    QPointF lastDragPos;
    QPoint firstPoint;
    QPoint secondPoint;
    bool firstPointSet = false;

    // 渲染图层开关
    bool control100 = false;
    bool controlshortest1 = false;
    bool controlshortest2 = false;

    int firstpointindex = 0;
    int secondpointindex = 0;
    QString xuanze;
    QString xuanze2;

    // 算法执行结果展示数据集
    QVector<int> getpath1;
    QVector<int> getpath2;
    QVector<int> result2;

    Ui::myWidget *ui;

    // 2. 核心：掌管后端数据的引擎大管家指针
    TrafficEngine *engine;
};

#endif // MYWIDGET_H