#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

// 并查集
vector<int> fa;
// int find(int x) {
//     if (fa[x] != x) fa[x] = find(fa[x]);
//     return fa[x];
// }//该算法的正确性依赖于路径压缩，
//如果x是根，那么返回fa[x]，这个仍然是根
//如果x不是根，那么不断递归，直到根，然后把fa[x]赋值为根
int find(int x){
    if(fa[x]==x)
        return x;
    return fa[x]=find(fa[x]);
}//这个算法就算是最后的return 是find(fa[x])也是正确的
bool unite(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return false;
    fa[y] = x;
    return true;
}

// DFS：找 a -> b 路径上最大边
bool dfs(int now, int target, int from, int& maxw,
         const vector<vector<pair<int, int>>>& mst) {
    if (now == target) return true;
    for (auto [to, w] : mst[now]) {
        if (to == from) continue;
        int old = maxw;
        maxw = max(maxw, w);
        if (dfs(to, target, now, maxw, mst))
            return true;
        maxw = old;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    sort(edges.begin(), edges.end());

    fa.resize(n + 1);
    for (int i = 1; i <= n; ++i) fa[i] = i;

    vector<vector<pair<int, int>>> mst(n + 1);
    int cnt = 0;
    for (auto& e : edges) {
        if (unite(e.u, e.v)) {
            mst[e.u].emplace_back(e.v, e.w);
            mst[e.v].emplace_back(e.u, e.w);
            cnt++;
            if (cnt == n - 1) break; // 生成树够 n-1 条边，停止
        }
    }

    int T;
    cin >> T;
    while (T--) {
        int a, b;
        cin >> a >> b;
        int ans = 0;
        dfs(a, b, -1, ans, mst);
        cout << ans << '\n';
    }
    return 0;
}
// #include <iostream>
// #include <vector>
// #include <algorithm>
// using namespace std;

// const int INF = 0x3f3f3f3f;

// struct Edge {
//     int u, v, w;
//     bool operator<(const Edge& other) const {
//         return w < other.w;
//     }
// };

// // 并查集
// vector<int> fa;
// int find(int x) {
//     if (fa[x] != x)
//         fa[x] = find(fa[x]);
//     return fa[x];
// }
// bool unite(int x, int y) {
//     x = find(x);
//     y = find(y);
//     if (x == y) return false;
//     fa[y] = x;
//     return true;
// }

// // Kruskal，输出 mst 邻接表，和 prim 函数签名对齐
// void kruskal(const vector<Edge>& edges,
//              vector<vector<pair<int, int>>>& tree,
//              int n) {
//     tree.clear();
//     tree.resize(n + 1);
//     fa.resize(n + 1);
//     for (int i = 1; i <= n; ++i) fa[i] = i;

//     vector<Edge> es = edges;
//     sort(es.begin(), es.end());

//     int cnt = 0;
//     for (auto& e : es) {
//         if (unite(e.u, e.v)) {
//             tree[e.u].emplace_back(e.v, e.w);
//             tree[e.v].emplace_back(e.u, e.w);
//             cnt++;
//             if (cnt == n - 1) break;
//         }
//     }
// }

// // 和之前 prim 配套的 DFS 一模一样，不改
// bool dfs(int now, int target, int fa_node, int& maxw,
//          const vector<vector<pair<int, int>>>& tree) {
//     if (now == target) return true;
//     for (auto [to, w] : tree[now]) {
//         if (to == fa_node) continue;
//         int old = maxw;
//         maxw = max(maxw, w);
//         if (dfs(to, target, now, maxw, tree))
//             return true;
//         maxw = old;
//     }
//     return false;
// }

// int main() {
//     ios::sync_with_stdio(false);
//     cin.tie(nullptr);
//     int n, m;
//     cin >> n >> m;
//     vector<Edge> edges(m);
//     for (int i = 0; i < m; ++i) {
//         cin >> edges[i].u >> edges[i].v >> edges[i].w;
//     }

//     vector<vector<pair<int, int>>> mst;
//     kruskal(edges, mst, n);

//     int T;
//     cin >> T;
//     while (T--) {
//         int a, b;
//         cin >> a >> b;
//         int ans = 0;
//         dfs(a, b, -1, ans, mst);
//         cout << ans << '\n';
//     }
//     return 0;
// }
