//这个和8D没啥区别
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

const int INF = INT_MAX / 2;
//本质贪心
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

struct Magic {
    int u, v, z;
    Magic(int u,int v,int z):u(u),v(v),z(z){}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, s, t;
    cin >> n >> s >> t;
    vector<vector<pair<int, int>>> G(n + 1);
    vector<Magic> magic;
    int m;
    cin >> m;
    for (int i = 0; i < m; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        G[a].emplace_back(b, c);
        G[b].emplace_back(a, c);
        magic.emplace_back(a,b,0);
        magic.emplace_back(b,a,0);
    }

    vector<int> ds = dijkstra(s, n, G);
    vector<int> dt = dijkstra(t, n, G);

    int bestTime = ds[t];
    int changePoint = -1;

    for (auto &e : magic) {
        int u = e.u, v = e.v, z = e.z;
        if (ds[u] != INF && dt[v] != INF) {
            int cand = ds[u] + z + dt[v];
            if (cand < bestTime || (cand == bestTime && u < changePoint)) {
                bestTime = cand;
                changePoint = u;
            }
        }
        if (ds[v] != INF && dt[u] != INF) {
            int cand = ds[v] + z + dt[u];
            if (cand < bestTime || (cand == bestTime && v < changePoint)) {
                bestTime = cand;
                changePoint = v;
            }
        }
    }

    cout << bestTime << ' ';
    if (changePoint == -1) {
        return 0;
    } else {
        cout << changePoint << endl;
    }
    
    return 0;
}
