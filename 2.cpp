#include"2.h"
#include"Function.h"
#include"test.h"
#include <QtGlobal>
QT_BEGIN_NAMESPACE
namespace Ui { class build; }
QT_END_NAMESPACE




myWidget::myWidget(QWidget *parent) : QWidget(parent) {
    setFixedSize(1200, 900);
    scaleFactor = 1.0;
    zoomPoint = QPointF(0, 0);
    generatepoint();
    //test(this);

}


void myWidget::generatepoint(){

    QString labels[5]={"医院","餐厅","火车站","公园","火葬场"};//标签

    QRandomGenerator random;//随机数生成

    int x,y;//坐标

    //初始化矩阵
    Mymatrix.resize(10000);
    for (int i = 0; i < 10000; ++i) {
        Mymatrix[i].resize(10000);
        for (int j = 0; j < 10000; ++j) {
            Mymatrix[i][j] = 0.0; // 初始化为0
        }
    }
    matrixPtoE.resize(10000);
    for (int i = 0; i < 10000; ++i) {
        matrixPtoE[i].resize(10000);
        for (int j = 0; j < 10000; ++j) {
            matrixPtoE[i][j] = -1; // 初始化为-1
        }
    }


    for(int j=1;j<=10;++j){
        for(int k=1;k<=10;++k){
            for(int i=1;i<=100;++i){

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





    for(int i=0;i<10000;++i){
        int loc=i/100;
        int count=0;
        //第一块区域
        for(int j=i+1;j<loc*100+100;++j){
            bool temp=1;
            for(int k=loc*100;k<loc*100+100;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,1,0))&&temp)
                for(int k=loc*100+1000;k<loc*100+1100;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
            if((exist(loc,-1,0))&&temp)
                for(int k=loc*100-1000;k<loc*100-900;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
            if((exist(loc,0,1))&&temp)
                for(int k=loc*100+100;k<loc*100+200;++k){
                    if(gg(points[k],points[i],points[j])) continue;
                    temp=0;
                    break;
                }
            if((exist(loc,0,-1))&&temp)
                for(int k=loc*100-100;k<loc*100;++k){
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
        for(int j=loc*100+100;j<loc*100+200;++j){
            bool temp=1;

            for(int k=loc*100;k<loc*100+100;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            for(int k=loc*100+100;k<loc*100+200;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,1,0))&&temp)
            for(int k=loc*100+1000;k<loc*100+1100;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,-1,0))&&temp)
            for(int k=loc*100-1000;k<loc*100-900;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,0,-1))&&temp)
            for(int k=loc*100-100;k<loc*100;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,-1,1))&&temp)
            for(int k=loc*100-900;k<loc*100-800;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,1,1))&&temp)
            for(int k=loc*100+1100;k<loc*100+1200;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,0,2))&&temp)
            for(int k=loc*100+200;k<loc*100+300;++k){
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
        for(int j=loc*100+1000;j<loc*100+1100;++j){
            bool temp=1;

            for(int k=loc*100;k<loc*100+100;++k){
            if(gg(points[k],points[i],points[j])) continue;
            temp=0;
            break;
            }
            for(int k=loc*100+1000;k<loc*100+1100;++k){
            if(gg(points[k],points[i],points[j])) continue;
            temp=0;
            break;
            }
            if((exist(loc,0,1))&&temp)
            for(int k=loc*100+100;k<loc*100+200;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,-1,0))&&temp)
            for(int k=loc*100-1000;k<loc*100-900;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,0,-1))&&temp)
            for(int k=loc*100-100;k<loc*100;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,-1,-1))&&temp)
            for(int k=loc*100-1000;k<loc*100-900;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,1,1))&&temp)
            for(int k=loc*100+1100;k<loc*100+1200;++k){
                if(gg(points[k],points[i],points[j])) continue;
                temp=0;
                break;
            }
            if((exist(loc,2,0))&&temp)
            for(int k=loc*100+2000;k<loc*100+2100;++k){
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
    QVector<int> a=primMST(Mymatrix,Myedges,matrixPtoE);
    givepriority(a,Mypoints);
    giveedgepriority(Mypoints,Myedges);

}




void myWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    int pointSize;

    painter.begin(this);

    // 设置缩放变换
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
                painter.setPen(Qt::black);
                painter.setBrush(Qt::black);
            }else if(Mypoints[i].priority==1){
                painter.setPen(Qt::green);
                painter.setBrush(Qt::green);
            }else if(Mypoints[i].priority==2){
                painter.setPen(Qt::blue);
                painter.setBrush(Qt::blue);
            }else if(Mypoints[i].priority==3){
                painter.setPen(Qt::red);
                painter.setBrush(Qt::red);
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
        if (scaleFactor >=8  ) {

        }
        if((Myedges[i].time/Myedges[i].n)<=1)painter.setPen(Qt::green);
        else if((Myedges[i].time/Myedges[i].n)<=2.5)painter.setPen(Qt::yellow);
        else if((Myedges[i].time/Myedges[i].n)<=4)painter.setPen(Qt::blue);
        else if((Myedges[i].time/Myedges[i].n)<=5.5)painter.setPen(Qt::red);
        else painter.setPen(Qt::black);
        painter.drawLine(Myedges[i].p.first, Myedges[i].p.second);
    }
    for(int i=0;i<Myedges.size();i++)
    {
        if((Myedges[i].time/Myedges[i].n)<=1)painter.setPen(Qt::green);
        else if((Myedges[i].time/Myedges[i].n)<=2.5)painter.setPen(Qt::yellow);
        else if((Myedges[i].time/Myedges[i].n)<=4)painter.setPen(Qt::blue);
        else if((Myedges[i].time/Myedges[i].n)<=5.5)painter.setPen(Qt::red);
        else painter.setPen(Qt::black);
        if(Myedges[i].MST==1){
            painter.drawLine(Myedges[i].p.first, Myedges[i].p.second);
        }
    }
    /*for(int i=0;i<getpath.size()-1;i++)
    {
        painter.setPen(Qt::red);
        painter.drawLine(Mypoints[getpath[i]].p,Mypoints[getpath[i+1]].p);

     }*/
      painter.end();
}

void myWidget::wheelEvent(QWheelEvent *event)
{
    // 获取鼠标滚轮滚动的角度
    int delta = event->angleDelta().y();

    // 计算缩放因子
    qreal factor = qPow(1.001, delta);

    // 保存当前的缩放中心点和缩放比例
    QPointF oldZoomPoint = zoomPoint;
    //qreal oldScaleFactor = scaleFactor;

    // 更新缩放比例
    scaleFactor *= factor;
    scaleFactor = qMax(0.1, qMin(scaleFactor, 10.0));

    // 设置新的缩放中心点
    zoomPoint = event->position();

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

void myWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        // 计算鼠标移动的距离
        QPointF delta = event->pos() - lastDragPos;

        // 更新缩放中心点
        zoomPoint -= delta;

        // 更新视图
        update();

        // 更新鼠标按下时的位置
        lastDragPos = event->pos();
    }

    // 将事件传递给基类处理其他鼠标移动事件
    QWidget::mouseMoveEvent(event);
}

void myWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // 清除鼠标按下时的位置
        lastDragPos = QPointF();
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
    }
}
