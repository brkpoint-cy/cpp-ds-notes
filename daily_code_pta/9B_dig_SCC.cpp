// #include<iostream>
// #include<vector>

// using namespace std;
// #define MAX 105

// void visit(int n){}

// void DFS(const vector<vector<int>>& gh,int st,vector<int>& visited){
//     visit(st);
//     visited[st]=1;
//     for(auto it:gh[st]){
//         if(visited[it]==0){
//             visit(it);
//             DFS(gh,it,visited);
//         }
//     }


// }

// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int num=0;
//     cin >> num;
//     vector<vector<vector<int>>> q;
//     for(int i=0;i<num;++i){
//         int m=0;
//         cin >> m;
//         for(int j=0;j<m;++j){
//             q[i][j].emplace_back(m);
//             int temp=0;
//             scanf("%d",&temp);
//             while(temp!=0){
//                 q[i][j].emplace_back(temp);
//             }
//         }
//     }
//     vector<int> adj(MAX);
//     for(int i=0;i<num;++i){
//         vector<int> visited(MAX,0);
//         for(auto it:q){
//             for(int j=1;j)
//             DFS(it,0,visited);
//         }
//     }
//     return 0;
// }

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>
using namespace std;

const int MAXN = 105;
vector<int> g[MAXN], gr[MAXN];
bool vis[MAXN];
vector<int> order;

// 正向DFS，记录后序顺序
void dfs1(int u) {
    vis[u] = true;
    for (int v : g[u]) {
        if (!vis[v]) dfs1(v);
    }
    order.push_back(u);
}

// 反向图DFS，找同一个强连通分量
void dfs2(int u) {
    vis[u] = true;
    for (int v : gr[u]) {
        if (!vis[v]) dfs2(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        for (int i = 1; i <= n; ++i) {
            g[i].clear();
            gr[i].clear();
        }
        order.clear();
        memset(vis, false, sizeof(vis));

        for (int u = 1; u <= n; ++u) {
            int v;
            while (cin >> v && v != 0) {
                g[u].push_back(v);
                gr[v].push_back(u);
            }
        }

        // 第一遍正向
        for (int i = 1; i <= n; ++i) {
            if (!vis[i]) dfs1(i);
        }
        memset(vis, false, sizeof(vis));
        int scc_cnt = 0;
        // 逆序在反图上DFS
        reverse(order.begin(), order.end());
        for (int u : order) {
            if (!vis[u]) {
                dfs2(u);
                scc_cnt++;
            }
        }
        cout << scc_cnt << '\n';
    }
    return 0;
}
