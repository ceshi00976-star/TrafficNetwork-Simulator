#include "TrafficEngine.h"
#include <QRandomGenerator>
#include <QDebug>
#include <cmath>
#include <limits>
#include <stack>
#include "trafficengine.h"   // 注意这里改成全小写（看修复2）
#include <queue>             // ⚠️ 就是漏了这一行！补上它！
#include <QRandomGenerator>
#include <QDebug>
#include <cmath>
#include <limits>
#include <stack>
// ==========================================
// 全局常量与独立辅助函数 (仅限内部使用)
// ==========================================
#define INF std::numeric_limits<double>::infinity()
const int INF2 = std::numeric_limits<int>::max();
const int n = 10000;

// 计算两点距离
static double distance2(QPoint p1, QPoint p2) {
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    return std::sqrt(dx * dx + dy * dy);
}

// 判断共线生成道路
static bool gg(QPoint x, QPoint y, QPoint z) {
    int x1=x.x(), y1=x.y(), x2=y.x(), y2=y.y(), x3=z.x(), y3=z.y();
    int d1=(x1-x2)*(x1-x2) + (y1-y2)*(y1-y2);
    int d2=(x1-x3)*(x1-x3) + (y1-y3)*(y1-y3);
    int d3=(x3-x2)*(x3-x2) + (y3-y2)*(y3-y2);
    if((d1+d2) < d3) return 0;
    return 1;
}

// 判断区域是否存在
static bool exist(int loc, int x, int y) {
    int row = loc / 10, col = loc % 10;
    row += x; col += y;
    if(row <= 9 && row >= 0 && col <= 9 && col >= 0) return 1;
    return 0;
}

// 泊松分布模拟车流
static int poissonRandom(double expected) {
    qreal randomFloat = QRandomGenerator::global()->generateDouble();
    return expected * randomFloat * 6;
}

// 赋予点优先级
static void givepriority(QVector<MyPoint>& mypoint) {
    for(int i = 0; i < mypoint.size(); i++) {
        if(i % 99 == 0)      { mypoint[i].priority = 3; mypoint[i].label = "火葬场"; }
        else if(i % 33 == 0) { mypoint[i].priority = 2; mypoint[i].label = "公园"; }
        else if(i % 9 == 0)  { mypoint[i].priority = 1; mypoint[i].label = "火车站"; }
        else                 { mypoint[i].priority = 0; mypoint[i].label = "餐厅"; }
    }
}

// 赋予边优先级与容量
static void giveedgepriority(QVector<MyPoint>& mypoint, QVector<MyEdge>& myedge) {
    for(int i = 0; i < myedge.size(); i++) {
        myedge[i].priority = qMax(mypoint[myedge[i].a].priority, mypoint[myedge[i].b].priority);
        myedge[i].v = (myedge[i].priority) * myedge[i].l + 2;
        myedge[i].n = myedge[i].v / 2;
        myedge[i].time = 60;
    }
}

// 自定义比较节点(Dijkstra使用)
struct Node {
    int vertex;
    double distance;
    bool operator>(const Node& other) const { return distance > other.distance; }
};


// ==========================================
// TrafficEngine 类方法实现
// ==========================================

TrafficEngine::TrafficEngine() {
    // 构造函数留空
}

// 1. 生成核心地图数据 (已优化：使用邻接表替代矩阵)
void TrafficEngine::generatepoint(int width, int height) {
    QRandomGenerator random;
    int x, y;

    // 初始化邻接表
    adjList.clear();
    adjList.resize(n);

    // 生成点
    int t = n / 100;
    for(int j = 1; j <= 10; ++j) {
        for(int k = 1; k <= 10; ++k) {
            for(int i = 1; i <= t; ++i) {
                x = random.bounded(width / 10) + (j - 1) * 120;
                y = random.bounded(height / 10) + (k - 1) * 90;
                points.append(QPoint(x, y));
                Mypoints.append(MyPoint(0, "医院", QPoint(x, y)));
            }
        }
    }

    // 生成边关系
    for(int i = 0; i < n; ++i) {
        int loc = i / t;
        int count = 0;

        // 第一块区域
        for(int j = i + 1; j < loc * t + t; ++j) {
            bool temp = 1;
            for(int k = loc * t; k < loc * t + t; ++k) {
                if(gg(points[k], points[i], points[j])) continue;
                temp = 0; break;
            }
            if((exist(loc, 1, 0)) && temp)
                for(int k = loc * t + 10 * t; k < loc * t + 11 * t; ++k) {
                    if(gg(points[k], points[i], points[j])) continue; temp = 0; break;
                }
            if((exist(loc, -1, 0)) && temp)
                for(int k = loc * t - 10 * t; k < loc * t - 9 * t; ++k) {
                    if(gg(points[k], points[i], points[j])) continue; temp = 0; break;
                }
            if((exist(loc, 0, 1)) && temp)
                for(int k = loc * t + t; k < loc * t + 2 * t; ++k) {
                    if(gg(points[k], points[i], points[j])) continue; temp = 0; break;
                }
            if((exist(loc, 0, -1)) && temp)
                for(int k = loc * t - t; k < loc * t; ++k) {
                    if(gg(points[k], points[i], points[j])) continue; temp = 0; break;
                }

            if(temp) {
                edges.append(qMakePair(points[i], points[j]));
                count++;
                int a = (Mypoints[i].priority < Mypoints[j].priority) ? Mypoints[i].priority : Mypoints[j].priority;
                double l = distance2(points[i], points[j]);

                MyEdge myedge = MyEdge(a, qMakePair(points[i], points[j]));
                myedge.l = l; myedge.a = i; myedge.b = j;
                Myedges.append(myedge);

                // 核心修改：将边加入邻接表，替代二维矩阵
                int edgeIdx = Myedges.size() - 1;
                adjList[i].push_back({j, edgeIdx});
                adjList[j].push_back({i, edgeIdx});
            }
        }
        if(count > 3) continue;

        // 第二块区域
        if(exist(loc, 0, 1))
            for(int j = loc * t + t; j < loc * t + 2 * t; ++j) {
                bool temp = 1;
                for(int k = loc * t; k < loc * t + t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                for(int k = loc * t + t; k < loc * t + 2 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 1, 0)) && temp) for(int k = loc * t + 10 * t; k < loc * t + 11 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, -1, 0)) && temp) for(int k = loc * t - 10 * t; k < loc * t - 9 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 0, -1)) && temp) for(int k = loc * t - t; k < loc * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, -1, 1)) && temp) for(int k = loc * t - 9 * t; k < loc * t - 8 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 1, 1)) && temp) for(int k = loc * t + 11 * t; k < loc * t + 12 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 0, 2)) && temp) for(int k = loc * t + 2 * t; k < loc * t + 3 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }

                if(temp) {
                    edges.append(qMakePair(points[i], points[j])); count++;
                    int a = (Mypoints[i].priority < Mypoints[j].priority) ? Mypoints[i].priority : Mypoints[j].priority;
                    double l = distance2(points[i], points[j]);

                    MyEdge myedge = MyEdge(a, qMakePair(points[i], points[j]));
                    myedge.l = l; myedge.a = i; myedge.b = j;
                    Myedges.append(myedge);

                    // 加入邻接表
                    int edgeIdx = Myedges.size() - 1;
                    adjList[i].push_back({j, edgeIdx});
                    adjList[j].push_back({i, edgeIdx});
                }
            }
        if(count > 3) continue;

        // 第三块区域
        if(exist(loc, 1, 0))
            for(int j = loc * t + 10 * t; j < loc * t + 11 * t; ++j) {
                bool temp = 1;
                for(int k = loc * t; k < loc * t + t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                for(int k = loc * t + 10 * t; k < loc * t + 11 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 0, 1)) && temp) for(int k = loc * t + t; k < loc * t + 2 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, -1, 0)) && temp) for(int k = loc * t - 10 * t; k < loc * t - 9 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 0, -1)) && temp) for(int k = loc * t - t; k < loc * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, -1, -1)) && temp) for(int k = loc * t - 10 * t; k < loc * t - 9 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 1, 1)) && temp) for(int k = loc * t + 11 * t; k < loc * t + 12 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }
                if((exist(loc, 2, 0)) && temp) for(int k = loc * t + 20 * t; k < loc * t + 21 * t; ++k) { if(gg(points[k], points[i], points[j])) continue; temp = 0; break; }

                if(temp) {
                    edges.append(qMakePair(points[i], points[j])); count++;
                    int a = (Mypoints[i].priority < Mypoints[j].priority) ? Mypoints[i].priority : Mypoints[j].priority;
                    double l = distance2(points[i], points[j]);

                    MyEdge myedge = MyEdge(a, qMakePair(points[i], points[j]));
                    myedge.l = l; myedge.a = i; myedge.b = j;
                    Myedges.append(myedge);

                    // 加入邻接表
                    int edgeIdx = Myedges.size() - 1;
                    adjList[i].push_back({j, edgeIdx});
                    adjList[j].push_back({i, edgeIdx});
                }
            }
        if(count > 3) continue;
    }

    // 图生成后，立即赋予属性并计算生成树
    givepriority(Mypoints);
    giveedgepriority(Mypoints, Myedges);
    primMST();
}

// 2. 最小生成树 (已优化：使用邻接表)
QVector<int> TrafficEngine::primMST() {
    int nodes = adjList.size();
    QVector<double> key(nodes, INF);
    QVector<int> parent(nodes, -1);
    QVector<bool> inMST(nodes, false);
    key[0] = 0;

    std::priority_queue<std::pair<double, int>, std::vector<std::pair<double, int>>, std::greater<std::pair<double, int>>> pq;
    pq.push({0, 0});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;

        for (const Neighbor& neighbor : adjList[u]) {
            int v = neighbor.targetPoint;
            double weight = Myedges[neighbor.edgeIndex].l;
            if (!inMST[v] && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
                pq.push({key[v], v});
                // 标记最小生成树的边
                Myedges[neighbor.edgeIndex].MST = true;
            }
        }
    }
    return parent;
}

// 3. 最短路径寻路 (已优化：使用邻接表极速版)
QVector<int> TrafficEngine::dijkstra2(int start, int end, int mode) {
    int nodes = adjList.size();
    QVector<double> distances(nodes, INF);
    QVector<int> previous(nodes, -1);
    QVector<bool> visited(nodes, false);
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    distances[start] = 0;
    pq.push({start, 0});

    while (!pq.empty()) {
        int u = pq.top().vertex;
        pq.pop();
        if (visited[u]) continue;
        visited[u] = true;

        if (u == end) break; // 提前退出，极大提速

        for (const Neighbor& neighbor : adjList[u]) {
            int v = neighbor.targetPoint;
            if (!visited[v]) {
                double edgeWeight = (mode == 0) ? Myedges[neighbor.edgeIndex].l
                                                : Myedges[neighbor.edgeIndex].time;
                double newDist = distances[u] + edgeWeight;
                if (newDist < distances[v]) {
                    distances[v] = newDist;
                    previous[v] = u;
                    pq.push({v, newDist});
                }
            }
        }
    }

    std::stack<int> path;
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
    if (result.size() == 1 && result[0] != start) return {};
    return result;
}

// 4. 找最近的100个点
QVector<int> TrafficEngine::GetClosestPoints(QPoint Now_p) {
    QVector<int> ret;
    std::priority_queue<std::pair<double, int>> pq;

    if(Now_p.x() <= 400 && Now_p.y() <= 300) {
        for(int i = 0; i < 66; i++) for(int j = 0; j < 66; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() > 400 && Now_p.x() <= 800 && Now_p.y() <= 300) {
        for(int i = 0; i < 100; i++) for(int j = 0; j < 66; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() > 800 && Now_p.x() <= 1200 && Now_p.y() <= 300) {
        for(int i = 33; i < 100; i++) for(int j = 0; j < 66; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() <= 400 && Now_p.y() > 300 && Now_p.y() <= 600) {
        for(int i = 0; i < 66; i++) for(int j = 0; j < 100; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() <= 800 && Now_p.x() > 400 && Now_p.y() > 300 && Now_p.y() <= 600) {
        for(int i = 0; i < Mypoints.size(); i++) { pq.push({distance2(Mypoints[i].p, Now_p), i}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() > 800 && Now_p.x() <= 1200 && Now_p.y() > 300 && Now_p.y() <= 600) {
        for(int i = 33; i < 100; i++) for(int j = 0; j < 100; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() <= 400 && Now_p.y() > 600 && Now_p.y() <= 900) {
        for(int i = 0; i < 66; i++) for(int j = 33; j < 100; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else if(Now_p.x() > 400 && Now_p.x() <= 800 && Now_p.y() > 600 && Now_p.y() <= 900) {
        for(int i = 0; i < 100; i++) for(int j = 33; j < 100; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    } else {
        for(int i = 33; i < 100; i++) for(int j = 33; j < 100; j++) { pq.push({distance2(Mypoints[i*100+j].p, Now_p), i*100+j}); if(pq.size() > 100) pq.pop(); }
    }

    while (!pq.empty()) {
        ret.push_back(pq.top().second);
        pq.pop();
    }
    return ret;
}

// 5. 获取距离最近的特定类型地点
double TrafficEngine::Getclosest(QPoint Now_p, QString name) {
    QVector<int> ret = GetClosestPoints(Now_p);
    double dis = distance2(Now_p, Mypoints[ret[0]].p);
    for(int i = 1; i < ret.size(); i++) {
        if(dis > distance2(Now_p, Mypoints[ret[i]].p) && Mypoints[ret[i]].label == name && distance2(Now_p, Mypoints[ret[i]].p) != 0) {
            dis = distance2(Now_p, Mypoints[ret[i]].p);
        }
    }
    return std::round(dis * 100.0) / 100.0;
}

// 6. 更新车流量 (已优化：移除了矩阵更新)
void TrafficEngine::updateEdges() {
    for (int i = 0; i < Myedges.size(); i++) {
        Myedges[i].n = poissonRandom(Myedges[i].v / 2.0);
        Myedges[i].uptime();
    }
}