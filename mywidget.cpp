#include "mywidget.h"
#include "ui_mywidget.h"
#include"Function.h"
#include"test.h"
#include <QtGlobal>

//调试用
const int n=10000;


//地图的初始化
myWidget::myWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::myWidget)
{


    ui->setupUi(this);
    ui->tableWidget->setAlternatingRowColors(true);
    setFixedSize(1800, 900);
    scaleFactor = 1.0;
    zoomPoint = QPointF(0, 0);
    generatepoint();
    QVector<int> a=primMST(Mymatrix,Myedges,matrixPtoE);
    givepriority(Mypoints);
    giveedgepriority(Mypoints,Myedges);
    ui->tableWidget->hide();
    // 设置表格的水平和垂直头部的拉伸模式
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->savebutton->hide();

}


//生成地图上的点
void myWidget::generatepoint(){

    QString labels[5]={"医院","餐厅","火车站","公园","火葬场"};//标签
    QRandomGenerator random;//随机数生成
    int x,y;//坐标
    //初始化矩阵
    Mymatrix.resize(n);
    Mymatrix2.resize(n);
    for (int i = 0; i < n; ++i) {
        Mymatrix[i].resize(n);
        Mymatrix2[i].resize(n);
        for (int j = 0; j < n; ++j) {
            Mymatrix[i][j] = 10000.0; // 初始化为1000
            Mymatrix2[i][j] = 10000.0;
        }
    }
    matrixPtoE.resize(n);
    for (int i = 0; i < n; ++i) {
        matrixPtoE[i].resize(n);
        for (int j = 0; j < n; ++j) {
            matrixPtoE[i][j] = -1; // 初始化为-1
        }
    }
    int t=n/100;//t表示每个区域的点数
    for(int j=1;j<=10;++j){
        for(int k=1;k<=10;++k){
            for(int i=1;i<=t;++i){
                x = random.bounded(width()/10)+(j-1)*(120);
                y = random.bounded(height()/10)+(k-1)*(90);
                points.append(QPoint(x, y));
                //调试
                //int a=getpriority(j,k,i);
                //QString b=labels[a];
                MyPoint point=MyPoint(0,"医院",QPoint(x, y));
                Mypoints.append(point);
            }
        }
    }

    for(int i=0;i<n;++i){
        int loc=i/t;
        int count=0;
        //第一块区域
        for(int j=i+1;j<loc*t+t;++j){
            bool temp=1;
            for(int k=loc*t;k<loc*t+t;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,1,0))&&temp)
                for(int k=loc*t+10*t;k<loc*t+11*t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
            if((exist(loc,-1,0))&&temp)
                for(int k=loc*t-10*t;k<loc*t-9*t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
            if((exist(loc,0,1))&&temp)
                for(int k=loc*t+t;k<loc*t+2*t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
            if((exist(loc,0,-1))&&temp)
                for(int k=loc*t-t;k<loc*t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }

            if(temp) {
                edges.append(qMakePair(points[i],points[j]));
                count++;
                //自己定义的边
                int a = (Mypoints[i].priority < Mypoints[j].priority) ? Mypoints[i].priority : Mypoints[j].priority;//取优先级高的
                //放进矩阵
                double l=pow((pow((points[i].x()-points[j].x()),2)+pow((points[i].y()-points[j].y()),2)),0.5);
                Mymatrix[i][j]=l;
                Mymatrix[j][i]=l;
                MyEdge myedge=MyEdge(a,qMakePair(points[i],points[j]));
                myedge.l=l;
                myedge.a=i;//把点放进边，使得边可以检索到点
                myedge.b=j;
                Myedges.append(myedge);
                matrixPtoE[i][j]=Myedges.size()-1;//把边放进点的矩阵，使得点可以检索到边
                matrixPtoE[j][i]=Myedges.size()-1;//把边放进点的矩阵，使得点可以检索到边
            }
        }
        if(count>3) continue;
        //第二块区域
        if(exist(loc,0,1))
            for(int j=loc*t+t;j<loc*t+2*t;++j){
                bool temp=1;

                for(int k=loc*t;k<loc*t+t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
                for(int k=loc*t+t;k<loc*t+2*t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
                if((exist(loc,1,0))&&temp)
                    for(int k=loc*t+10*t;k<loc*t+11*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,-1,0))&&temp)
                    for(int k=loc*t-10*t;k<loc*t-9*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,0,-1))&&temp)
                    for(int k=loc*t-t;k<loc*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,-1,1))&&temp)
                    for(int k=loc*t-9*t;k<loc*t-8*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,1,1))&&temp)
                    for(int k=loc*t+11*t;k<loc*t+12*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,0,2))&&temp)
                    for(int k=loc*t+2*t;k<loc*t+3*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }

                if(temp) {
                    edges.append(qMakePair(points[i],points[j]));
                    count++;
                    //自己定义的边
                    int a = (Mypoints[i].priority < Mypoints[j].priority) ? Mypoints[i].priority : Mypoints[j].priority;//取优先级高的
                    //放进矩阵
                    double l=pow((pow((points[i].x()-points[j].x()),2)+pow((points[i].y()-points[j].y()),2)),0.5);
                    Mymatrix[i][j]=l;
                    Mymatrix[j][i]=l;
                    MyEdge myedge=MyEdge(a,qMakePair(points[i],points[j]));
                    myedge.l=l;
                    myedge.a=i;
                    myedge.b=j;
                    Myedges.append(myedge);
                    matrixPtoE[i][j]=Myedges.size()-1;//把边放进点的矩阵，使得点可以检索到边
                    matrixPtoE[j][i]=Myedges.size()-1;//把边放进点的矩阵，使得点可以检索到边
                }


            }
        if(count>3) continue;
        //第三块区域
        if(exist(loc,1,0))
            for(int j=loc*t+10*t;j<loc*t+11*t;++j){
                bool temp=1;

                for(int k=loc*t;k<loc*t+t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
                for(int k=loc*t+10*t;k<loc*t+11*t;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
                if((exist(loc,0,1))&&temp)
                    for(int k=loc*t+t;k<loc*t+2*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,-1,0))&&temp)
                    for(int k=loc*t-10*t;k<loc*t-9*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,0,-1))&&temp)
                    for(int k=loc*t-t;k<loc*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,-1,-1))&&temp)
                    for(int k=loc*t-10*t;k<loc*t-9*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,1,1))&&temp)
                    for(int k=loc*t+11*t;k<loc*t+12*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }
                if((exist(loc,2,0))&&temp)
                    for(int k=loc*t+20*t;k<loc*t+21*t;++k){
                        if(gg(points[k],points[i],points[j])) continue;
                        temp=0;
                        break;
                    }


                if(temp) {
                    edges.append(qMakePair(points[i],points[j]));
                    count++;
                    //自己定义的边
                    int a = (Mypoints[i].priority < Mypoints[j].priority) ? Mypoints[i].priority : Mypoints[j].priority;//取优先级高的
                    //放进矩阵
                    double l=pow((pow((points[i].x()-points[j].x()),2)+pow((points[i].y()-points[j].y()),2)),0.5);
                    Mymatrix[i][j]=l;
                    Mymatrix[j][i]=l;
                    MyEdge myedge=MyEdge(a,qMakePair(points[i],points[j]));
                    myedge.l=l;
                    myedge.a=i;
                    myedge.b=j;
                    Myedges.append(myedge);
                    matrixPtoE[i][j]=Myedges.size()-1;//把边放进点的矩阵，使得点可以检索到边
                    matrixPtoE[j][i]=Myedges.size()-1;//把边放进点的矩阵，使得点可以检索到边
                }
            }
        if(count>3) continue;
    }

}


//地图绘制
void myWidget::paintEvent(QPaintEvent *event) {

    Q_UNUSED(event);
    int pointSize;
    painter.begin(this);
    // 设置缩放变换
    // 定义最小和最大的缩放因子
    const qreal minScaleFactor = 1; // 最小缩放倍数
    const qreal maxScaleFactor = 12.0; // 最大缩放倍数

    // 在设置缩放因子之前，先进行范围限定
    scaleFactor = qMin(qMax(scaleFactor, minScaleFactor), maxScaleFactor);
    painter.translate(zoomPoint);
    painter.scale(scaleFactor, scaleFactor);
    painter.translate(-zoomPoint);
    for (int i = 0; i < points.size(); ++i) {
        if (scaleFactor >=1 && scaleFactor <2 ) {
            pointSize = 4;
            if (Mypoints[i].priority < 3)continue;
        }//绘制优先级>=3的点
        if (scaleFactor >=2 && scaleFactor <4 ) {
            pointSize = 3;
            if (Mypoints[i].priority < 2)continue;
        }//绘制优先级>=2的点
        if (scaleFactor >=4 && scaleFactor <8 ) {
            pointSize = 2;
            if (Mypoints[i].priority < 1)continue;
        }//绘制优先级>=1的点
        if (scaleFactor >=8 ) {
            pointSize = 1;
        }//绘制优先级>=0的点
        if(Mypoints[i].priority==0){
            painter.setPen(QColor(75, 116, 178));
            painter.setBrush(QColor(75, 116, 178));
        }else if(Mypoints[i].priority==1){
            painter.setPen(QColor(78, 171, 144));
            painter.setBrush(QColor(78, 171, 144));
        }else if(Mypoints[i].priority==2){
            painter.setPen(QColor(233, 196, 107));
            painter.setBrush(QColor(233, 196, 107));
        }else if(Mypoints[i].priority==3){
            painter.setPen(QColor(230, 111, 81));
            painter.setBrush(QColor(230, 111, 81));
        }
        painter.drawEllipse(points[i], pointSize, pointSize);
    }

    //绘制边
    for (int i = 0; i < Myedges.size(); ++i) {
        if (scaleFactor >=1 && scaleFactor <2 ) {
            if (Myedges[i].priority < 3 )continue;
        }
        if (scaleFactor >=2 && scaleFactor <4 ) {
            if (Myedges[i].priority < 2 )continue;
        }
        if (scaleFactor >=4 && scaleFactor <8 ) {
            if (Myedges[i].priority < 1 )continue;
        }
        if (scaleFactor >=8) {

        }
        if((Myedges[i].time/Myedges[i].l)<=1)painter.setPen(QColor(42, 157, 140));
        else if((Myedges[i].time/Myedges[i].l)<=6)painter.setPen(QColor(138, 176, 125));
        else if((Myedges[i].time/Myedges[i].l)<=7)painter.setPen(QColor(233, 196, 107));
        else if((Myedges[i].time/Myedges[i].l)<=8)painter.setPen(QColor(230, 111, 81));
        else painter.setPen(QColor(193, 18, 33));
        painter.drawLine(Myedges[i].p.first, Myedges[i].p.second);
    }
    for(int i=0;i<Myedges.size();i++)
    {
        if((Myedges[i].time/Myedges[i].l)<=1)painter.setPen(QColor(42, 157, 140));
        else if((Myedges[i].time/Myedges[i].l)<=6)painter.setPen(QColor(138, 176, 125));
        else if((Myedges[i].time/Myedges[i].l)<=7)painter.setPen(QColor(233, 196, 107));
        else if((Myedges[i].time/Myedges[i].l)<=8)painter.setPen(QColor(230, 111, 81));
        else painter.setPen(QColor(193, 18, 33));
        if(Myedges[i].MST==1){
            painter.drawLine(Myedges[i].p.first, Myedges[i].p.second);
        }
    }

    //别删
    /*for(int i=0;i<primtree.size();i++)
    {
        qDebug()<<i;
        qDebug()<<primtree[i].first<<" "<<primtree[i].second;
        painter.setPen(QColor(0, 255, 0));
        painter.drawLine(Mypoints[primtree[i].first].p,Mypoints[primtree[i].second].p);
    }*/
    if(control100)
    {
        for(int i=0;i<result2.size();i++)
        {
            QPen pen(Qt::NoPen);
            QBrush brush(QColor(244, 210, 243));
            painter.setPen(pen);
            painter.setBrush(brush);

            //QPolygonF starPolygon = calculateStarPoints(Mypoints[result2[i]].p, 5);
            // 绘制五角星
            //painter.drawPolygon(starPolygon);

            painter.drawEllipse(Mypoints[result2[i]].p, 3, 3);

        }
        QPen pen;
        pen.setColor(QColor(53, 183, 119));
        pen.setWidth(1);
        painter.setPen(pen);
        for(int j=0;j<Myedges.size();j++)
        {
            if(Myedges[j].relation==1)
                painter.drawLine(Mypoints[Myedges[j].a].p,Mypoints[Myedges[j].b].p);
        }
        QPolygonF starPolygon = calculateStarPoints(Mypoints[firstpointindex].p, 5);
        //绘制五角星
        painter.setPen(QColor(255, 0, 0));
        painter.drawPolygon(starPolygon);

    }

    if(controlshortest1)
    {

        QPen pen(Qt::NoPen);
        QBrush brush(QColor(244, 210, 243)); // 金色
        painter.setPen(pen);
        painter.setBrush(brush);
        QPolygonF starPolygon1 = calculateStarPoints(Mypoints[firstpointindex].p, 10);
        painter.drawPolygon(starPolygon1);
        QPolygonF starPolygon2 = calculateStarPoints(Mypoints[secondpointindex].p, 10);
        painter.drawPolygon(starPolygon2);
        for(int i=0;i<getpath1.size()-1;i++)
        {
            QPen pen;
            pen.setColor(QColor(53, 183, 119));
            pen.setWidth(3);
            painter.setPen(pen);
            painter.drawLine(Mypoints[getpath1[i]].p,Mypoints[getpath1[i+1]].p);
        }
    }
    //controlshortest1=0;

    if(controlshortest2)
    {
        QPen pen(Qt::NoPen);
        QBrush brush(QColor(244, 210, 243)); // 金色
        painter.setPen(pen);
        painter.setBrush(brush);
        QPolygonF starPolygon1 = calculateStarPoints(Mypoints[firstpointindex].p, 10);
        painter.drawPolygon(starPolygon1);
        QPolygonF starPolygon2 = calculateStarPoints(Mypoints[secondpointindex].p, 10);
        painter.drawPolygon(starPolygon2);

        for(int i=0;i<getpath2.size()-1;i++)
        {
            QPen pen;
            pen.setColor(QColor(53, 183, 119));
            pen.setWidth(3);
            painter.setPen(pen);
            painter.drawLine(Mypoints[getpath2[i]].p,Mypoints[getpath2[i+1]].p);
        }
    }
    //controlshortest1=0;

    painter.end();
}


//鼠标滚轮滑动实现地图缩放
void myWidget::wheelEvent(QWheelEvent *event)
{
    // 获取鼠标滚轮滚动的角度
    int delta = event->angleDelta().y();

    // 计算缩放因子
    qreal factor = qPow(1.001, delta);

    // 保存当前的缩放中心点和缩放比例
    QPointF oldZoomPoint = zoomPoint;

    // 更新缩放比例
    scaleFactor *= factor;
    scaleFactor = qMax(0.1, qMin(scaleFactor, 10.0));

    // 设置新的缩放中心点
    zoomPoint = event->position();

    qDebug()<<zoomPoint<<" "<<factor<<" "<<scaleFactor;

    // 创建属性动画对象
    QPropertyAnimation *animation = new QPropertyAnimation(this, "zoomPoint");

    // 设置动画的起始值和目标值，以及过渡时间
    animation->setStartValue(oldZoomPoint);
    animation->setEndValue(zoomPoint);
    animation->setDuration(500); // 过渡时间为 500 毫秒

    // 启动动画
    animation->start();

    // 更新视图
    update();
}


//鼠标移动实现地图拖拽
void myWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        // 计算鼠标移动的距离
        QPointF delta = event->position() - lastDragPos;

        // 更新缩放中心点
        zoomPoint -= delta;

        // 更新视图
        update();

        // 更新鼠标按下时的位置
        lastDragPos = event->position();
    }

    // 将事件传递给基类处理其他鼠标移动事件
    QWidget::mouseMoveEvent(event);
}


//与鼠标点击绑定查找地点
int findNearestPoint(QPoint &clickPos,QVector<MyPoint> Mypoints)
{
    // 查找最近的点
    double minDistance = 1000;
    int nearestIndex = -1;
    for (int i = 0; i < Mypoints.size(); i++)
    {
        double distance2 = distance(clickPos,Mypoints[i].p);
        if (distance2 < minDistance)
        {
            minDistance = distance2;
            nearestIndex = i;
        }
    }
    return nearestIndex;
}


//鼠标点击
void myWidget::mousePressEvent(QMouseEvent *event)
{

      if (event->button() == Qt::LeftButton)
            {
                if (!firstPointSet)
                {
                   firstPoint = event->position().toPoint();
                    // 确保 zoomPoint 是 QPointF 类型，并获取其 x 坐标
                    qreal zoomPointX = zoomPoint.x();

                    // 计算新的 x 坐标
                    int newX = zoomPointX + (firstPoint.x() - zoomPointX) / scaleFactor;

                    // 更新 firstPoint 的 x 坐标
                    firstPoint.setX(newX);

                    // 确保 zoomPoint 是 QPointF 类型，并获取其 y 坐标
                    qreal zoomPointY = zoomPoint.y();

                    // 计算新的 y 坐标
                    int newY = zoomPointY + (firstPoint.y() - zoomPointY) / scaleFactor;

                    // 更新 firstPoint 的 y 坐标
                    firstPoint.setY(newY);

                    firstPointSet = true;
                    //qDebug() << "First point set at:" << firstPoint;
                    firstpointindex= findNearestPoint(firstPoint,Mypoints);
                    qDebug() << "First point set at:" << Mypoints[firstpointindex].p;

                }
                else
                {
                    secondPoint = event->position().toPoint();

                    // 确保 zoomPoint 是 QPointF 类型，并获取其 x 坐标
                    qreal zoomPointX = zoomPoint.x();

                    // 计算新的 x 坐标
                    int newX = zoomPointX + (secondPoint.x() - zoomPointX) / scaleFactor;

                    // 更新 firstPoint 的 x 坐标
                    secondPoint.setX(newX);

                    // 确保 zoomPoint 是 QPointF 类型，并获取其 y 坐标
                    qreal zoomPointY = zoomPoint.y();

                    // 计算新的 y 坐标
                    int newY = zoomPointY + (secondPoint.y() - zoomPointY) / scaleFactor;

                    // 更新 firstPoint 的 y 坐标
                    secondPoint.setY(newY);
                    //qDebug() << "Second point set at:" << secondPoint;
                    secondpointindex= findNearestPoint(secondPoint,Mypoints);
                    qDebug() << "Second point set at:" << Mypoints[secondpointindex].p;
                    // 在这里可以对两个点进行操作，比如计算距离、绘制直线等

                    firstPointSet = false; // 重置为false，以便下一次点击

                }


            }

    // 将事件传递给基类处理其他鼠标释放事件
    QWidget::mouseReleaseEvent(event);
}


//定时事件
void myWidget::timerEvent(QTimerEvent* ev){
    if(ev->timerId() == id1){
        qDebug() << "Timer event occurred!"; // 输出调试信息
        updateEdges();
        update();
    }
}


// 每分钟更新 Myedges[i].n 的槽函数
void myWidget::updateEdges() {
    for (int i = 0; i < Myedges.size(); i++) {
        Myedges[i].n = poissonRandom(Myedges[i].v/2);
        Myedges[i].uptime();
        Mymatrix2[Myedges[i].a][Myedges[i].b]=Myedges[i].time;
        Mymatrix2[Myedges[i].b][Myedges[i].a]=Myedges[i].time;
    }
}


//按钮查找最近100个地点
void myWidget::on_find100_clicked()
{
    ui->savebutton->hide();
    control100=1;
    controlshortest1=0;
    controlshortest2=0;
    QStringList items;

    items << "附近100个地点" << "餐厅" << "火车站" << "公园"<<"火葬场";
    xuanze = QInputDialog::getItem(this, tr("选择一个选项"), tr("请选择关系:"), items);

    if(xuanze=="附近100个地点")
    {
        result2=GetClosestPoints(Mypoints,Mypoints[firstpointindex].p);
    }
    else
    {
        result2=GetClosestPoints(Mypoints,Mypoints[firstpointindex].p);
        QVector<int> result1;
        for(int i=0;i<result2.size();i++)
        {
            if(Mypoints[result2[i]].label==xuanze)
            {  result1.append(result2[i]);
            }
        }
        result2.clear();
        result2=result1;
    }

    int a=0,b=0,c=0,d=0;
    for(int i=0;i<result2.size();i++)
    {
        if(Mypoints[result2[i]].label=="餐厅")a++;
        else if(Mypoints[result2[i]].label=="火车站")b++;
        else if(Mypoints[result2[i]].label=="公园")c++;
        else d++;
    }

    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(4);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->show();

    QStringList labels = {"附近餐厅数量", "附近火车站数量", "附近公园数量", "附近火葬场数量"};
    QList<QVariant> labels2={a,b,c,d};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        QTableWidgetItem *item2 = new QTableWidgetItem(labels2[i].toString());
        item->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item);
        item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 1, item2);
    }


    zoomPoint=Mypoints[firstpointindex].p;
    scaleFactor=4.21766;


    for(int j=0;j<Myedges.size();j++)
    {
        Myedges[j].relation=0;
    }

    for(int i=0;i<result2.size();i++)
    {
        for(int j=0;j<Myedges.size();j++)
        {
            if(Myedges[j].a==result2[i]||Myedges[j].b==result2[i])
                Myedges[j].relation=1;
        }
     }

    update();
}


//按钮查找两点之间最短路径
void myWidget::on_findshort_clicked()
{
    ui->savebutton->hide();
    control100=0;


    QStringList items;
    items << "静态最短路径" << "动态最短路径" ;
    xuanze2 = QInputDialog::getItem(this, tr("选择一个选项"), tr("请选择关系:"), items);
    double s=0;


    if(xuanze2=="静态最短路径"){
        controlshortest1=1;
        controlshortest2=0;
        getpath1.clear();
        //QVector<QVector<int>> path1(n, QVector<int>(n, 0));
        //QVector<int> result=dijkstra(Mymatrix,firstpointindex,secondpointindex,path1,Mypoints);
        //getPath(path1,getpath1,firstpointindex,secondpointindex);
        getpath1=dijkstra2(Mymatrix,firstpointindex,secondpointindex);
        for(int i=0;i<getpath1.size()-1;i++){
            s+=distance(Mypoints[getpath1[i]].p,Mypoints[getpath1[i+1]].p);
        }
        s=std::round(s * 100.0) / 100.0;
        update();}

    if(xuanze2=="动态最短路径"){
        s=0;
        controlshortest1=0;
        controlshortest2=1;
        getpath2.clear();
        //QVector<QVector<int>> path2(n, QVector<int>(n, 0));
        //QVector<int> result2=dijkstra(Mymatrix2,firstpointindex,secondpointindex,path2,Mypoints);
        //getPath(path2,getpath2,firstpointindex,secondpointindex);
        getpath2=dijkstra2(Mymatrix2,firstpointindex,secondpointindex);
        for(int i=0;i<getpath2.size()-1;i++){
            s+=distance(Mypoints[getpath2[i]].p,Mypoints[getpath2[i+1]].p);
        }
        s=std::round(s * 100.0) / 100.0;
        update();}

    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(8);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->show();
    QStringList labels = {"起点", "终点", "直线距离", "实际距离", "目的地最近餐厅距离", "目的地最近火车站距离", "目的地最近公园距离", "目的地最近火葬场距离"};
    QStringList la={"餐厅","火车站","公园","火葬场"};
    double a=Getclosest(Mypoints,Mypoints[secondpointindex].p,la[0]);
    double b=Getclosest(Mypoints,Mypoints[secondpointindex].p,la[1]);
    double c=Getclosest(Mypoints,Mypoints[secondpointindex].p,la[2]);
    double d=Getclosest(Mypoints,Mypoints[secondpointindex].p,la[3]);
    double x=std::round(distance(Mypoints[firstpointindex].p,Mypoints[secondpointindex].p) * 100.0) / 100.0;
    QList<QVariant> labels2={Mypoints[firstpointindex].label,Mypoints[secondpointindex].label,x,s,a,b,c,d};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        QTableWidgetItem *item2 = new QTableWidgetItem(labels2[i].toString());
        item->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item);
        item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 1, item2);
    }
}


//按钮更新车流量
void myWidget::on_update_clicked()
{
    control100=0;
    controlshortest1=0;
    controlshortest2=0;
    updateEdges();
    update();

    ui->savebutton->hide();
    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(5);
    ui->tableWidget->setColumnCount(2);
    ui->tableWidget->show();

    int a=0,b=0,c=0,d=0,e=0;
    for(int i=0;i<Myedges.size();i++)
    {
        if((Myedges[i].time/Myedges[i].l)<=1)a++;
        else if((Myedges[i].time/Myedges[i].l)<=6)b++;
        else if((Myedges[i].time/Myedges[i].l)<=7)c++;
        else if((Myedges[i].time/Myedges[i].l)<=8)d++;
        else e++;
    }

    QStringList labels = {"当前畅通道路数量", "当前基本畅通道路数量", "当前轻度拥堵道路数量", "当前拥堵道路数量", "当前严重拥堵道路数量"};
    QList<QVariant> labels2={a,b,c,d,e};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        QTableWidgetItem *item2 = new QTableWidgetItem(labels2[i].toString());
        item->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 0, item);
        item2->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 1, item2);
    }
}


//按钮更新我的收藏夹
void myWidget::on_collect_clicked()
{
    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(8);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->show();
    ui->savebutton->show();

    QStringList labels = {"x坐标", "y坐标", "属性", "备注"};
    for (int i = 0; i < labels.size(); ++i) {
        QTableWidgetItem *item = new QTableWidgetItem(labels[i]);
        item->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(0, i, item);
    }

    Mypoints2.append(Mypoints[firstpointindex]);
    Mybeizhu.push_back("0000");
    for(int i=0;i<Mypoints2.size();i++)
    {
        QList<QVariant> labels2={Mypoints2[i].p.x(),Mypoints2[i].p.y(),Mypoints2[i].label,Mybeizhu[i]};
        for (int j = 0; j < labels2.size(); ++j) {
            QTableWidgetItem *item2 = new QTableWidgetItem(labels2[j].toString());
            item2->setTextAlignment(Qt::AlignCenter);
            ui->tableWidget->setItem(i+1, j, item2);}
    }


}


//保存按钮
void myWidget::on_savebutton_clicked()
{
    Mybeizhu.clear();
    for (int column = 1; column <= 7; ++column)
    { // 从第二列到第八列
        QTableWidgetItem *item = ui->tableWidget->item(column, 3); // 第四行
        if (item)
        {
            Mybeizhu.push_back(item->text());
        }
    }
}
