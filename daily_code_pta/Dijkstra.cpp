#include <iostream>
#include <algorithm>
using namespace std;

const int MAX = 15005;
const int INF = 0x3f3f3f3f;

struct Edge {
    int VerAdj;
    int cost;
    Edge* link;
};
struct Vertex {
    int VerName;
    Edge* adjacent;
};

// 找未选中、dist 最小的点
int FindMin(const int selected[], int dist[], int n) {
    int v = -1;
    int mininum = INF;
    for (int i = 0; i < n; ++i) {
        if (selected[i] == 0 && dist[i] < mininum) {
            mininum = dist[i];
            v = i;
        }
    }
    return v;
}

// 求顶点 u 的出度
int getOutDegree(const Vertex Graph[], int u) {
    int cnt = 0;
    for (Edge* p = Graph[u].adjacent; p != nullptr; p = p->link) {
        cnt++;
    }
    return cnt;
}


void Dijkstra(const Vertex Graph[], int st, int n, int dist[], int pre[], int cntNode[]) {
    int selected[MAX] = {0};
    fill(dist, dist + n, INF);
    fill(pre, pre + n, -1);
    fill(cntNode, cntNode + n, 0);

    dist[st] = 0;
    cntNode[st] = 1;

    for (int i = 0; i < n; ++i) {
        int v = FindMin(selected, dist, n);
        if (v == -1) return;
        selected[v] = 1;

        for (Edge* p = Graph[v].adjacent; p != nullptr; p = p->link) {
            int w = p->VerAdj;
            int c = p->cost;
            if (selected[w]) continue;

            if (dist[w] > dist[v] + c) {
                dist[w] = dist[v] + c;
                pre[w] = v;
                cntNode[w] = cntNode[v] + 1;
            } else if (dist[w] == dist[v] + c) {//距离优先；距离相等选顶点更少的路径
                if (cntNode[v] + 1 < cntNode[w]) {
                    pre[w] = v;
                    cntNode[w] = cntNode[v] + 1;
                }
            }
        }
    }
}

// 递归回溯输出路径
void printPath(const int pre[], int v) {
    if (pre[v] != -1) {
        printPath(pre, pre[v]);
        cout << "->";
    }
    cout << v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Vertex Graph[MAX];
    int n, e;
    while (cin >> n >> e) {
        // 初始化邻接表头
        for (int i = 0; i < n; ++i) {
            Graph[i].VerName = i;
            Graph[i].adjacent = nullptr;
        }

        // 建图：头插法
        for (int i = 0; i < e; ++i) {
            int a, b, c;
            cin >> a >> b >> c;
            Edge* newEdge = new Edge;
            newEdge->VerAdj = b;
            newEdge->cost = c;
            newEdge->link = Graph[a].adjacent;
            Graph[a].adjacent = newEdge;
        }

        int dist[MAX];
        int pre[MAX];
        int cntNode[MAX];
        Dijkstra(Graph, 0, n, dist, pre, cntNode);

        // 按终点递增顺序输出，0 不输出、不可达不输出
        for (int v = 1; v < n; ++v) {
            if (dist[v] != INF) {
                printPath(pre, v);
                cout << '\n';
            }
        }
         // 释放链表内存
        for (int i = 0; i < n; ++i) {
            Edge* p = Graph[i].adjacent;
            while (p != nullptr) {
                Edge* tmp = p;
                p = p->link;
                delete tmp;
            }
        }
    }

   
    return 0;
}
