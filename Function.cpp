#include"Function.h"

// 定义无穷大
#define INF std::numeric_limits<double>::infinity()

const int INF2 = std::numeric_limits<int>::max();


//计算两点之间距离
double distance(QPoint p1, QPoint p2) {
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    return std::sqrt(dx * dx + dy * dy);
}


//寻找距离最近的一百个点
QVector<int> GetClosestPoints(QVector<MyPoint>& mypoint,QPoint Now_p){
    QVector<int> ret;
    std::priority_queue<std::pair<double, int> > pq; // 存放100个点的堆.
    //第一个区域
    if(Now_p.x()<=400&&Now_p.y()<=300){
        for(int i=0;i<66;i++){
            for(int j=0;j<66;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第二个区域
    if(Now_p.x()>400&&Now_p.x()<=800&&Now_p.y()<=300){
        for(int i=0;i<100;i++){
            for(int j=0;j<66;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第三个区域
    if(Now_p.x()>800&&Now_p.x()<=1200&&Now_p.y()<=300){
        for(int i=33;i<100;i++){
            for(int j=0;j<66;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第四个区域
    if(Now_p.x()<=400&&Now_p.y()>300&&Now_p.y()<=600){
        for(int i=0;i<66;i++){
            for(int j=0;j<100;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第五个区域
    if(Now_p.x()<=800&&Now_p.x()>400&&Now_p.y()>300&&Now_p.y()<=600){
        for (int i = 0; i <mypoint.size(); i++)
        {
            pq.push({distance(mypoint[i].p, Now_p), i}); // priority_queue默认大顶堆
            if (pq.size() > 100) pq.pop();
        }
    }
    //第六个区域
    if(Now_p.x()>800&&Now_p.x()<=1200&&Now_p.y()>300&&Now_p.y()<=600){
        for(int i=33;i<100;i++){
            for(int j=0;j<100;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第七个区域
    if(Now_p.x()<=400&&Now_p.y()>600&&Now_p.y()<=900){
        for(int i=0;i<66;i++){
            for(int j=33;j<100;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第八个区域
    if(Now_p.x()>400&&Now_p.x()<=800&&Now_p.y()>600&&Now_p.y()<=900){
        for(int i=0;i<100;i++){
            for(int j=33;j<100;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }
    //第九个区域
    if(Now_p.x()>800&&Now_p.x()<=1200&&Now_p.y()>600&&Now_p.y()<=900){
        for(int i=33;i<100;i++){
            for(int j=33;j<100;j++){
                pq.push({distance(mypoint[i*100+j].p, Now_p), i*100+j}); // priority_queue默认大顶堆
                if (pq.size() > 100) pq.pop();
            }
        }
    }

    // 把最近的至多100个点放入ret返回，返回的为对应的编号索引数组
    while (!pq.empty()) {
        auto x = pq.top();
        pq.pop();
        ret.push_back(x.second);

    }
    return ret;
}


//寻找距离最近的地点距离
double Getclosest(QVector<MyPoint>& mypoint,QPoint Now_p,QString name){
     QVector<int> ret=GetClosestPoints(mypoint,Now_p);
     double dis=distance(Now_p,mypoint[ret[0]].p);
     for(int i=1;i<ret.size();i++){
         if(dis>distance(Now_p,mypoint[ret[i]].p)&&mypoint[ret[i]].label==name&&distance(Now_p,mypoint[ret[i]].p)!=0){
             dis=distance(Now_p,mypoint[ret[i]].p);
         }
     }
     return  std::round(dis * 100.0) / 100.0;//保留两位小数
}


// Prim算法实现最小生成树
QVector<int> primMST(const QVector<QVector<double>>& Mymatrix,QVector<MyEdge>& Myedges,const QVector<QVector<int>>& martixptoe) {
    int n = Mymatrix.size(); // 邻接矩阵的大小
    QVector<double> key(n, INF); // 用于存储顶点到最小生成树的最小权重
    QVector<int> parent(n, -1); // 用于存储最小生成树中的父节点
    QVector<bool> inMST(n, false); // 用于标记顶点是否已经在最小生成树中
    key[0] = 0; // 从第一个顶点开始构建最小生成树
    for (int i = 0; i < n - 1; ++i) {
        int u = -1;
        for (int v = 0; v < n; ++v) {
            if (!inMST[v] && (u == -1 || key[v] < key[u])) {
                u = v;
            }
        }
        inMST[u] = true;
        for (int v = 0; v < n; ++v) {
            if (Mymatrix[u][v] != 0 && !inMST[v] && Mymatrix[u][v] < key[v]) {
                key[v] = Mymatrix[u][v];
                parent[v] = u;
            }
        }
    }
    for (int i = 1; i < n; ++i) {
        Myedges[martixptoe[i][parent[i]]].MST=true;//标记最小生成树的边
    }
    return parent;
}


//单源最短路径
QVector<int> dijkstra(const QVector<QVector<double>>& graph, int start,int end, QVector<QVector<int>>& path,QVector<MyPoint> Mypoints) {
    int n = graph.size();
    QVector<int> dist(n, INF2);
    QVector<bool> visited(n, false);
    dist[start] = 0;
    int x1=Mypoints[start].p.x()<Mypoints[end].p.x()?Mypoints[start].p.x():Mypoints[end].p.x();
    x1=x1/100;
    int y1=Mypoints[start].p.y()<Mypoints[end].p.y()?Mypoints[start].p.y():Mypoints[end].p.y();
    x1=x1/100;
    int x2=Mypoints[start].p.x()>Mypoints[end].p.x()?Mypoints[start].p.x():Mypoints[end].p.x();
    x1=x1/100;
    int y2=Mypoints[start].p.y()>Mypoints[end].p.y()?Mypoints[start].p.y():Mypoints[end].p.y();
    x1=x1/100;
    for (int i = 0; i < n; ++i) {
        int u = -1;
        for (int j = 0; j < n; ++j) {
            if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                u = j;
            }
        }
        if (dist[u] == INF2) break;
        visited[u] = true;
        if(u==end) break;
        for (int v = 0; v < n ; ++v) {
            if(Mypoints[v].p.x()/100>=x1-1&&Mypoints[v].p.x()/100<=x2+1&&Mypoints[v].p.y()/100>=y1-1&&Mypoints[v].p.y()/100<=y2+1) continue;
            if (graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                path[v].clear();
                path[v].push_back(u);
            }
            else if (graph[u][v] != 0 && dist[u] + graph[u][v] == dist[v]) {
                path[v].push_back(u);
            }
        }
    }
    return dist;
}


//获取最短路径
void getPath(const QVector<QVector<int>>& path, QVector<int>& getpath,int start, int end) {
    if (start == end) {
        getpath.append(start);
    }
    else {
        for (int prev : path[end]) {
            getPath(path, getpath, start, prev);
            getpath.append(end);
        }
    }
}


//点的优先级赋予
void givepriority(QVector<MyPoint>& mypoint){
    for(int i=0;i<mypoint.size();i++)
    {
        if(i%99==0)
        {
            mypoint[i].priority=3;
            mypoint[i].label="火葬场";
        }
        else if(i%33==0)
        {
            mypoint[i].priority=2;
            mypoint[i].label="公园";
        }
        else if(i%9==0)
        {
            mypoint[i].priority=1;
            mypoint[i].label="火车站";
        }
        else
        {
            mypoint[i].priority=0;
            mypoint[i].label="餐厅";
        }

    }
}


//边的优先级赋予以及初始化车容量
void giveedgepriority(QVector<MyPoint>& mypoint,QVector<MyEdge>& myedge){
    for(int i=0;i<myedge.size();i++){
        myedge[i].priority=qMax(mypoint[myedge[i].a].priority,mypoint[myedge[i].b].priority);
        myedge[i].v=(myedge[i].priority)*myedge[i].l+2;
        myedge[i].n=myedge[i].v/2;
        myedge[i].time=60;
    }
}


//判断共线生成道路
bool gg(QPoint x,QPoint y,QPoint z)
{
    int x1=x.x(),y1=x.y(),x2=y.x(),y2=y.y(),x3=z.x(),y3=z.y();
    int d1=(x1-x2)*(x1-x2)+(y1-y2)*(y1-y2);
    int d2=(x1-x3)*(x1-x3)+(y1-y3)*(y1-y3);
    int d3=(x3-x2)*(x3-x2)+(y3-y2)*(y3-y2);
    if((d1+d2)<d3) {
        return 0;
    }
    return 1;
}


//判断区域是否存在
bool exist(int loc,int x,int y){
    int row=loc/10,col=loc%10;
    row+=x;col+=y;
    if(row<=9&&row>=0&&col<=9&&col>=0) return 1;
    return 0;

}


//计算泊松分布
int poissonRandom(double expected) {
    /*if (expected <= 0) {
        qDebug() << "Error: Expected value must be positive." << endl;
        return -1; // 返回一个特殊值或抛出异常，视情况而定
    }

    std::random_device rd;
    std::mt19937 gen(rd());

    try {
        std::poisson_distribution<int> poisson(expected);
        return poisson(gen);
    } catch(const std::exception& e) {
        qDebug() << "Exception caught: " << e.what() << endl;
        return -1; // 返回一个特殊值或抛出异常，视情况而定
    }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::poisson_distribution<> poissonDist(expected); // 泊松分布，平均值为5

        // 生成随机事件的间隔时间
        int interval = poissonDist(gen);
        return interval;*/
    // 生成一个范围在 [0, 1] 的随机浮点数
    qreal randomFloat = QRandomGenerator::global()->generateDouble();
    return expected*randomFloat*6;
}


//绘制生成五角星
QPolygonF calculateStarPoints(const QPointF &center, qreal radius)
{
    const qreal PI = 3.14159265358979323846264338327950288419717;
    const int numPoints = 5;
    const qreal angleIncrement = 2 * PI / numPoints;
    qreal angle = -PI / 2.0; // 起始角度

    QPolygonF polygon;

    for (int i = 0; i < numPoints; ++i) {
        QPointF outerPoint(center.x() + radius * qCos(angle),
                           center.y() + radius * qSin(angle));
        polygon << outerPoint;

        QPointF innerPoint(center.x() + radius * 0.5 * qCos(angle + angleIncrement / 2),
                           center.y() + radius * 0.5 * qSin(angle + angleIncrement / 2));
        polygon << innerPoint;

        angle += angleIncrement; // 增加72度，以绘制下一个顶点
    }

    return polygon;
}


//自定义比较点集
struct Node {
    int vertex;
    double distance;
    bool operator>(const Node& other) const {
        return distance > other.distance;
    }
};


//优先队列实现单源最短路径
QVector<int> dijkstra2(const QVector<QVector<double>>& graph, int start, int end) {
    int n = graph.size();
    QVector<double> distances(n, INF);
    QVector<int> previous(n, -1);
    QVector<bool> visited(n, false);
    // 优先队列用于找到最短距离的未访问顶点
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    // 从起始点开始
    distances[start] = 0;
    pq.push({start, 0});
    while (!pq.empty()) {
        int u = pq.top().vertex;
        pq.pop();

        if (visited[u]) continue;
        visited[u] = true;
        // 检查所有相邻的顶点
        for (int v = 0; v < n; ++v) {
            if (graph[u][v] != INF && !visited[v]) {
                double newDist = distances[u] + graph[u][v];
                if (newDist < distances[v]) {
                    distances[v] = newDist;
                    previous[v] = u;
                    pq.push({v, newDist});
                }
            }
        }
    }
    // 构造从起始点到终点的最短路径
    stack<int> path;
    int current = end;
    while (current != -1) {
        path.push(current);
        current = previous[current];
    }
    QVector<int> result;
    while (!path.empty()) {
        result.push_back(path.top());
        path.pop();
    }
    // 如果路径只有一个点且不是起点，说明没有路径
    if (result.size() == 1 && result[0] != start) {
        return {};
    }
    return result;
}


//自定义比较边集
struct Edge {
    int from;
    int to;
    double weight;
    Edge(int _from, int _to, double _weight) : from(_from), to(_to), weight(_weight) {}
};


//优先队列实现prim最小生成树
QVector<QPair<Point, Point> > prim3(const QVector<QVector<double>>& distanceMatrix) {
    int n = distanceMatrix.size(); // 点的数量
    QVector<bool> visited(n, false); // 标记点是否已经加入最小生成树
    QVector<QPair<Point, Point>> edges; // 最小生成树的边
    std::priority_queue<QPair<double, Point>, std::vector<QPair<double, Point>>, CompareDistance> pq; // 优先队列，用于选择下一个顶点

    // 从第一个点开始
    visited[0] = true;
    for (int i = 1; i < n; ++i) {
        if (distanceMatrix[0][i] != 0) { // 添加与第一个点相连的边到优先队列
            pq.push(qMakePair(distanceMatrix[0][i], Point(0, i)));
        }
    }

    while (!pq.empty()) {
        auto current = pq.top();
        pq.pop();
        Point p1 = current.second;
        Point p2(current.second.y, current.second.x); // 为了输出格式方便，这里交换一下点的顺序
        if (visited[p1.y] && visited[p1.x]) continue; // 如果两个点都已经加入了最小生成树，则跳过
        visited[p1.y] = true;

        edges.push_back(qMakePair(p1, p2)); // 将找到的边添加到最小生成树中

        for (int i = 0; i < n; ++i) {
            if (!visited[i] && distanceMatrix[p1.y][i] != 0) { // 如果点未加入最小生成树，并且与当前点相连
                pq.push(qMakePair(distanceMatrix[p1.y][i], Point(p1.y, i))); // 添加相连的边到优先队列
            }
        }
    }

    return edges;
}
