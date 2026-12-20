#include<iostream>
#include<algorithm>

using namespace std;

const int MAX=105;
const int INF=0x3f3f3f3f;

void InitGraph(int adj[][MAX], int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            adj[i][j] = INF;
        }
    }
}
//path是用于存储中间节点
void floyd(const int adj[][MAX],int path[][MAX],int dist[][MAX],int n){
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            path[i][j]=-1;
            dist[i][j]=(i==j)?0:adj[i][j];
        }
    }
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            for(int k=0;k<n;++k){
                if(dist[i][k]!=INF&&dist[k][j]!=INF&&dist[i][j]>dist[i][k]+dist[k][j]){
                    dist[i][j]=dist[i][k]+dist[k][j];
                    path[i][j]=k;
                }
            }
        }
    }
}

bool cmp(const pair<int, int>& a, const pair<int, int>& b) {
    if (a.first != b.first)
        return a.first < b.first;
    return a.second < b.second;
}


void FindCheap(const int dist[MAX][MAX],int n){
    pair<int,int> expense[MAX];
    for(int i=0;i<n;++i){
        int cost = 0;
        for(int j=0;j<n;++j){
            if(dist[i][j]!=INF){
                cost += dist[i][j];
            }
        }
        expense[i].first=cost;
        expense[i].second=i;
    }
    sort(expense,expense+n,cmp);
    //这里的sort对于pair是先比较第一个元素，在第一个元素相等的时候再比较第二个元素
    cout << expense[0].second << endl;
}



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, e;
    // 多组数据，读到 cin 失败为止
    while (cin >> n >> e) {
        int adj[MAX][MAX];
        int path[MAX][MAX];
        int dist[MAX][MAX];
        InitGraph(adj, n);
        int a, b, c;
        for (int i = 0; i < e; ++i) {
            cin >> a >> b >> c;
            adj[a][b] = c;
            adj[b][a] = c;
        }
        floyd(adj,path,dist,n);
        FindCheap(dist,n);

    }
    return 0;
}
