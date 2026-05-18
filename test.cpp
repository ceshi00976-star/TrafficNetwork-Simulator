#include"test.h"

void test(myWidget *myWidget,int a)
{
    /*//测试两点间最短路径，绘画有点小问题
    QVector<QVector<int>> path(10000, QVector<int>(10000, 0));
    QVector<int> getpath2;
    QVector<int> result=dijkstra(myWidget->Mymatrix,5800,path);
    for(int i=0;i<result.size();i++)
        qDebug()<<result[i]<<endl;
    getPath(path,getpath2,5800,0);
    for(int j=0;j<getpath2.size()-1;j++){
        qDebug()<<getpath2[j]<<"-";
    }


    //绘画有点小问题
    myWidget->painter.begin(myWidget);
    for(int i=0;i<getpath2.size()-1;i++)
    {
        myWidget->painter.setPen(Qt::red);

        myWidget->painter.drawLine(myWidget->Mypoints[getpath2[i]].p,myWidget->Mypoints[getpath2[i+1]].p);

     }
     myWidget->painter.end();*/


     //测试100个点
     QVector<int> result2=GetClosestPoints(myWidget->Mypoints,myWidget->Mypoints[a].p);
     for(int j=0;j<result2.size()-1;j++){
         qDebug()<<result2[j]<<"-";
     }
}
