#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int INF = 0x3f3f3f3f;

// Prim 生成最小生成树，tree 保存 MST 的邻接表
void prim(const vector<vector<pair<int, int>>>& G,
          vector<vector<pair<int, int>>>& tree,
          int n) {
    tree.clear();
    tree.resize(n + 1);
    vector<bool> vis(n + 1, false);
    vector<int> key(n + 1, INF);
    vector<int> pre(n + 1, -1); // pre[v]：v 在 MST 上的父节点
    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> heap;

    key[1] = 0;
    heap.emplace(0, 1);

    while (!heap.empty()) {
        auto [w, u] = heap.top();
        heap.pop();
        if (vis[u]) continue;
        vis[u] = true;
        // 选中 u，把它和父节点的边加入 MST
        if (pre[u] != -1) {
            tree[u].emplace_back(pre[u], w);
            tree[pre[u]].emplace_back(u, w);
        }
        for (auto [v, c] : G[u]) {
            if (!vis[v] && key[v] > c) {
                key[v] = c;
                pre[v] = u;
                heap.emplace(c, v);
            }
        }
    }
}

// DFS：从 now 出发，找 target，记录路上最大边权
bool dfs(int now, int target, int fa, int& maxw,
         const vector<vector<pair<int, int>>>& tree) {
    if (now == target) return true;
    for (auto [to, w] : tree[now]) {
        if (to == fa) continue;
        int old = maxw;
        maxw = max(maxw, w);
        if (dfs(to, target, now, maxw, tree)) {
            return true;
        }
        maxw = old; // 回溯
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> G(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        G[a].emplace_back(b, c);
        G[b].emplace_back(a, c);
    }
    vector<vector<pair<int, int>>> mst;
    prim(G, mst, n);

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

