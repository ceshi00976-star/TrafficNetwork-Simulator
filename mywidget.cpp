#include "mywidget.h"
#include "ui_mywidget.h"
#include <QInputDialog>
#include <QPropertyAnimation>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QTimerEvent>
#include <QDebug>
#include <qmath.h>

// ==========================================
// 辅助绘图/数学函数 (保留在 UI 供画图使用)
// ==========================================
double distance(QPoint p1, QPoint p2) {
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    return std::sqrt(dx * dx + dy * dy);
}

QPolygonF calculateStarPoints(const QPointF &center, qreal radius) {
    const qreal PI = 3.14159265358979323846;
    const int numPoints = 5;
    const qreal angleIncrement = 2 * PI / numPoints;
    qreal angle = -PI / 2.0;
    QPolygonF polygon;
    for (int i = 0; i < numPoints; ++i) {
        polygon << QPointF(center.x() + radius * qCos(angle), center.y() + radius * qSin(angle));
        polygon << QPointF(center.x() + radius * 0.5 * qCos(angle + angleIncrement / 2),
                           center.y() + radius * 0.5 * qSin(angle + angleIncrement / 2));
        angle += angleIncrement;
    }
    return polygon;
}

// 找点击位置最近的点
int findNearestPoint(QPoint &clickPos, QVector<MyPoint>& Mypoints) {
    double minDistance = 1000;
    int nearestIndex = -1;
    for (int i = 0; i < Mypoints.size(); i++) {
        double distance2 = distance(clickPos, Mypoints[i].p);
        if (distance2 < minDistance) {
            minDistance = distance2;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}

// ==========================================
// 核心窗口类实现
// ==========================================

myWidget::myWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::myWidget)
{
    ui->setupUi(this);
    ui->tableWidget->setAlternatingRowColors(true);
    setFixedSize(1800, 900);
    scaleFactor = 1.0;
    zoomPoint = QPointF(0, 0);

    // 【核心接线】：启动数据引擎大管家！
    engine = new TrafficEngine();

    // 呼叫引擎，让它去生成地图、排布路网 (传入当前界面的宽高)
    engine->generatepoint(this->width(), this->height());

    ui->tableWidget->hide();
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->savebutton->hide();
}

myWidget::~myWidget()
{
    delete ui;
    delete engine; // 释放引擎内存
}

// ==========================================
// 界面绘制 (全部从 engine 里拿数据)
// ==========================================
void myWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    int pointSize;
    painter.begin(this);


    // 开启抗锯齿，让点和线变得极其平滑圆润！
    painter.setRenderHint(QPainter::Antialiasing, true);

    // ... 下面的代码保持不变 ...

    const qreal minScaleFactor = 1;
    const qreal maxScaleFactor = 12.0;
    scaleFactor = qMin(qMax(scaleFactor, minScaleFactor), maxScaleFactor);

    painter.translate(zoomPoint);
    painter.scale(scaleFactor, scaleFactor);
    painter.translate(-zoomPoint);

    // 1. 绘制点
    for (int i = 0; i < engine->points.size(); ++i) {
        if (scaleFactor >=1 && scaleFactor <2 ) {
            pointSize = 4;
            if (engine->Mypoints[i].priority < 3) continue;
        }
        if (scaleFactor >=2 && scaleFactor <4 ) {
            pointSize = 3;
            if (engine->Mypoints[i].priority < 2) continue;
        }
        if (scaleFactor >=4 && scaleFactor <8 ) {
            pointSize = 2;
            if (engine->Mypoints[i].priority < 1) continue;
        }
        if (scaleFactor >=8 ) pointSize = 1;

        if(engine->Mypoints[i].priority == 0) {
            painter.setPen(QColor(75, 116, 178)); painter.setBrush(QColor(75, 116, 178));
        } else if(engine->Mypoints[i].priority == 1) {
            painter.setPen(QColor(78, 171, 144)); painter.setBrush(QColor(78, 171, 144));
        } else if(engine->Mypoints[i].priority == 2) {
            painter.setPen(QColor(233, 196, 107)); painter.setBrush(QColor(233, 196, 107));
        } else if(engine->Mypoints[i].priority == 3) {
            painter.setPen(QColor(230, 111, 81)); painter.setBrush(QColor(230, 111, 81));
        }
        painter.drawEllipse(engine->points[i], pointSize, pointSize);
    }

    // 2. 绘制边
    for (int i = 0; i < engine->Myedges.size(); ++i) {
        if (scaleFactor >=1 && scaleFactor <2 && engine->Myedges[i].priority < 3 ) continue;
        if (scaleFactor >=2 && scaleFactor <4 && engine->Myedges[i].priority < 2 ) continue;
        if (scaleFactor >=4 && scaleFactor <8 && engine->Myedges[i].priority < 1 ) continue;

        if((engine->Myedges[i].time / engine->Myedges[i].l) <= 1) painter.setPen(QColor(42, 157, 140));
        else if((engine->Myedges[i].time / engine->Myedges[i].l) <= 6) painter.setPen(QColor(138, 176, 125));
        else if((engine->Myedges[i].time / engine->Myedges[i].l) <= 7) painter.setPen(QColor(233, 196, 107));
        else if((engine->Myedges[i].time / engine->Myedges[i].l) <= 8) painter.setPen(QColor(230, 111, 81));
        else painter.setPen(QColor(193, 18, 33));

        painter.drawLine(engine->Myedges[i].p.first, engine->Myedges[i].p.second);
    }

    // 绘制最小生成树
    for(int i = 0; i < engine->Myedges.size(); i++) {
        if((engine->Myedges[i].time / engine->Myedges[i].l) <= 1) painter.setPen(QColor(42, 157, 140));
        else if((engine->Myedges[i].time / engine->Myedges[i].l) <= 6) painter.setPen(QColor(138, 176, 125));
        else if((engine->Myedges[i].time / engine->Myedges[i].l) <= 7) painter.setPen(QColor(233, 196, 107));
        else if((engine->Myedges[i].time / engine->Myedges[i].l) <= 8) painter.setPen(QColor(230, 111, 81));
        else painter.setPen(QColor(193, 18, 33));

        if(engine->Myedges[i].MST == 1) {
            painter.drawLine(engine->Myedges[i].p.first, engine->Myedges[i].p.second);
        }
    }

    // 绘制 100 个点的高亮
    if(control100) {
        for(int i = 0; i < result2.size(); i++) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(244, 210, 243));
            painter.drawEllipse(engine->Mypoints[result2[i]].p, 3, 3);
        }
        QPen pen(QColor(53, 183, 119));
        pen.setWidth(1);
        painter.setPen(pen);
        for(int j = 0; j < engine->Myedges.size(); j++) {
            if(engine->Myedges[j].relation == 1)
                painter.drawLine(engine->Mypoints[engine->Myedges[j].a].p, engine->Mypoints[engine->Myedges[j].b].p);
        }
        painter.setPen(QColor(255, 0, 0));
        painter.drawPolygon(calculateStarPoints(engine->Mypoints[firstpointindex].p, 5));
    }

    // 绘制最短路径 (静态/动态)
    if(controlshortest1 || controlshortest2) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(244, 210, 243));
        painter.drawPolygon(calculateStarPoints(engine->Mypoints[firstpointindex].p, 10));
        painter.drawPolygon(calculateStarPoints(engine->Mypoints[secondpointindex].p, 10));

        QVector<int>& path = controlshortest1 ? getpath1 : getpath2;
        QPen pen(QColor(53, 183, 119));
        pen.setWidth(3);
        painter.setPen(pen);
        for(int i = 0; i < path.size() - 1; i++) {
            painter.drawLine(engine->Mypoints[path[i]].p, engine->Mypoints[path[i+1]].p);
        }
    }
    painter.end();
}

// ==========================================
// 交互事件 (鼠标/滚轮)
// ==========================================
void myWidget::wheelEvent(QWheelEvent *event) {
    int delta = event->angleDelta().y();
    qreal factor = qPow(1.001, delta);
    QPointF oldZoomPoint = zoomPoint;
    scaleFactor = qMax(0.1, qMin(scaleFactor * factor, 10.0));
    zoomPoint = event->position();

    QPropertyAnimation *animation = new QPropertyAnimation(this, "zoomPoint");
    animation->setStartValue(oldZoomPoint);
    animation->setEndValue(zoomPoint);
    animation->setDuration(500);
    animation->start();
    update();
}

void myWidget::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        zoomPoint -= (event->position() - lastDragPos);
        update();
        lastDragPos = event->position();
    }
    QWidget::mouseMoveEvent(event);
}

void myWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        QPoint* targetPoint = !firstPointSet ? &firstPoint : &secondPoint;
        *targetPoint = event->position().toPoint();

        targetPoint->setX(zoomPoint.x() + (targetPoint->x() - zoomPoint.x()) / scaleFactor);
        targetPoint->setY(zoomPoint.y() + (targetPoint->y() - zoomPoint.y()) / scaleFactor);

        if (!firstPointSet) {
            firstPointSet = true;
            firstpointindex = findNearestPoint(firstPoint, engine->Mypoints);
            qDebug() << "First point set at:" << engine->Mypoints[firstpointindex].p;
        } else {
            secondpointindex = findNearestPoint(secondPoint, engine->Mypoints);
            qDebug() << "Second point set at:" << engine->Mypoints[secondpointindex].p;
            firstPointSet = false;
        }

        // 【关键修复 1】：数据更新完后，强制通知界面立刻重新画图！
        update();
    }

    // 【关键修复 2】：顺便修复了原代码里的一个小笔误 (把 Release 改回了 Press)
    QWidget::mousePressEvent(event);
}

// ==========================================
// 业务逻辑 (定时器与按钮槽)
// ==========================================
void myWidget::timerEvent(QTimerEvent* ev) {
    if(ev->timerId() == id1){
        engine->updateEdges(); // 让引擎去更新车流量
        update();
    }
}

void myWidget::on_find100_clicked() {
    ui->savebutton->hide();
    control100 = 1; controlshortest1 = 0; controlshortest2 = 0;

    QStringList items;
    items << "附近100个地点" << "餐厅" << "火车站" << "公园" << "火葬场";
    xuanze = QInputDialog::getItem(this, tr("选择一个选项"), tr("请选择关系:"), items);

    // 让引擎去找最近的100个点
    result2 = engine->GetClosestPoints(engine->Mypoints[firstpointindex].p);

    if(xuanze != "附近100个地点") {
        QVector<int> result1;
        for(int i = 0; i < result2.size(); i++) {
            if(engine->Mypoints[result2[i]].label == xuanze) result1.append(result2[i]);
        }
        result2 = result1;
    }

    int a = 0, b = 0, c = 0, d = 0;
    for(int i = 0; i < result2.size(); i++) {
        if(engine->Mypoints[result2[i]].label == "餐厅") a++;
        else if(engine->Mypoints[result2[i]].label == "火车站") b++;
        else if(engine->Mypoints[result2[i]].label == "公园") c++;
        else d++;
    }

    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(4);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->show();

    QStringList labels = {"附近餐厅数量", "附近火车站数量", "附近公园数量", "附近火葬场数量"};
    QList<QVariant> labels2 = {a, b, c, d};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        QTableWidgetItem *item2 = new QTableWidgetItem(labels2[i].toString());
        item->setTextAlignment(Qt::AlignCenter); item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item); ui->tableWidget->setItem(i, 1, item2);
    }

    zoomPoint = engine->Mypoints[firstpointindex].p;
    scaleFactor = 4.21766;

    for(int j = 0; j < engine->Myedges.size(); j++) engine->Myedges[j].relation = 0;
    for(int i = 0; i < result2.size(); i++) {
        for(int j = 0; j < engine->Myedges.size(); j++) {
            if(engine->Myedges[j].a == result2[i] || engine->Myedges[j].b == result2[i])
                engine->Myedges[j].relation = 1;
        }
    }
    update();
}

void myWidget::on_findshort_clicked() {
    ui->savebutton->hide();
    control100 = 0;
    QStringList items; items << "静态最短路径" << "动态最短路径";
    xuanze2 = QInputDialog::getItem(this, tr("选择选项"), tr("请选择:"), items);
    double s = 0;

    if(xuanze2 == "静态最短路径"){
        controlshortest1 = 1; controlshortest2 = 0;
        getpath1 = engine->dijkstra2(firstpointindex, secondpointindex, 0); // 叫引擎算静态
        for(int i = 0; i < getpath1.size() - 1; i++)
            s += distance(engine->Mypoints[getpath1[i]].p, engine->Mypoints[getpath1[i+1]].p);
    } else {
        controlshortest1 = 0; controlshortest2 = 1;
        getpath2 = engine->dijkstra2(firstpointindex, secondpointindex, 1); // 叫引擎算动态
        for(int i = 0; i < getpath2.size() - 1; i++)
            s += distance(engine->Mypoints[getpath2[i]].p, engine->Mypoints[getpath2[i+1]].p);
    }
    s = std::round(s * 100.0) / 100.0;
    update();

    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(8);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->show();

    QStringList labels = {"起点", "终点", "直线距离", "实际距离", "最近餐厅距离", "最近火车站距离", "最近公园距离", "最近火葬场距离"};
    QStringList la = {"餐厅", "火车站", "公园", "火葬场"};

    double a = engine->Getclosest(engine->Mypoints[secondpointindex].p, la[0]);
    double b = engine->Getclosest(engine->Mypoints[secondpointindex].p, la[1]);
    double c = engine->Getclosest(engine->Mypoints[secondpointindex].p, la[2]);
    double d = engine->Getclosest(engine->Mypoints[secondpointindex].p, la[3]);
    double x = std::round(distance(engine->Mypoints[firstpointindex].p, engine->Mypoints[secondpointindex].p) * 100.0) / 100.0;

    QList<QVariant> labels2 = {engine->Mypoints[firstpointindex].label, engine->Mypoints[secondpointindex].label, x, s, a, b, c, d};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        QTableWidgetItem *item2 = new QTableWidgetItem(labels2[i].toString());
        item->setTextAlignment(Qt::AlignCenter); item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item); ui->tableWidget->setItem(i, 1, item2);
    }
}

void myWidget::on_update_clicked() {
    control100 = 0; controlshortest1 = 0; controlshortest2 = 0;
    engine->updateEdges();
    update();

    ui->savebutton->hide();
    ui->tableWidget->clear(); ui->tableWidget->setRowCount(5); ui->tableWidget->setColumnCount(2); ui->tableWidget->show();

    int a=0, b=0, c=0, d=0, e=0;
    for(int i = 0; i < engine->Myedges.size(); i++) {
        double ratio = engine->Myedges[i].time / engine->Myedges[i].l;
        if(ratio <= 1) a++; else if(ratio <= 6) b++; else if(ratio <= 7) c++; else if(ratio <= 8) d++; else e++;
    }

    QStringList labels = {"当前畅通道路", "基本畅通道路", "轻度拥堵道路", "当前拥堵道路", "严重拥堵道路"};
    QList<QVariant> labels2 = {a, b, c, d, e};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        QTableWidgetItem *item2 = new QTableWidgetItem(labels2[i].toString());
        item->setTextAlignment(Qt::AlignCenter); item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item); ui->tableWidget->setItem(i, 1, item2);
    }
}

void myWidget::on_collect_clicked() {
    ui->tableWidget->clear(); ui->tableWidget->setRowCount(8); ui->tableWidget->setColumnCount(4); ui->tableWidget->show(); ui->savebutton->show();

    QStringList labels = {"x坐标", "y坐标", "属性", "备注"};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        item->setTextAlignment(Qt::AlignCenter); ui->tableWidget->setItem(0, i, item);
    }

    engine->Mypoints2.append(engine->Mypoints[firstpointindex]);
    engine->Mybeizhu.push_back("0000");
    for(int i = 0; i < engine->Mypoints2.size(); i++) {
        QList<QVariant> labels2 = {engine->Mypoints2[i].p.x(), engine->Mypoints2[i].p.y(), engine->Mypoints2[i].label, engine->Mybeizhu[i]};
        for (int j = 0; j < labels2.size(); ++j) {
            QTableWidgetItem *item2 = new QTableWidgetItem(labels2[j].toString());
            item2->setTextAlignment(Qt::AlignCenter); ui->tableWidget->setItem(i+1, j, item2);
        }
    }
}

void myWidget::on_savebutton_clicked() {
    engine->Mybeizhu.clear();
    for (int column = 1; column <= 7; ++column) {
        QTableWidgetItem *item = ui->tableWidget->item(column, 3);
        if (item) engine->Mybeizhu.push_back(item->text());
    }
}