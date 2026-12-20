#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int INF = INT_MAX / 2;

// Dijkstra：邻接表是 vector<vector<pair<int,int>>>
vector<int> dijkstra(int start, int n, const vector<vector<pair<int, int>>> &adj) {
    vector<int> dist(n + 1, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;//小根堆优化findmin操作
    dist[start] = 0;
    pq.emplace(0, start);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                pq.emplace(dist[v], v);
            }
        }
    }
    return dist;
}

struct Metro {
    int u, v, z;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s, t;
    while (cin >> n >> s >> t) {
        vector<vector<pair<int, int>>> bus(n + 1);
        int m;
        cin >> m;
        for (int i = 0; i < m; ++i) {
            int a, b, c;
            cin >> a >> b >> c;
            bus[a].emplace_back(b, c);
            bus[b].emplace_back(a, c);
        }
        int k;
        cin >> k;
        vector<Metro> metro(k);
        for (int i = 0; i < k; ++i) {
            cin >> metro[i].u >> metro[i].v >> metro[i].z;
        }

        vector<int> ds = dijkstra(s, n, bus);
        vector<int> dt = dijkstra(t, n, bus);

        int bestTime = ds[t];//全bus从s到t的最短时间
        int changePoint = -1;

        for (auto &e : metro) {
            int u = e.u, v = e.v, z = e.z;
            // 方向 u -> v，换乘点 u
            if (ds[u] != INF && dt[v] != INF) {
                int cand = ds[u] + z + dt[v];
                if (cand < bestTime || (cand == bestTime && u < changePoint)) {
                    bestTime = cand;
                    changePoint = u;
                }
            }
            // 方向 v -> u，换乘点 v（轻轨双向）
            if (ds[v] != INF && dt[u] != INF) {
                int cand = ds[v] + z + dt[u];
                if (cand < bestTime || (cand == bestTime && v < changePoint)) {
                    bestTime = cand;
                    changePoint = v;
                }
            }
        }

        cout << bestTime << '\n';
        if (changePoint == -1) {
            cout << "no metro\n";
        } else {
            cout << changePoint << '\n';
        }
    }
    return 0;
}
