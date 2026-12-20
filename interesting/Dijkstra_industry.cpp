#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <utility>

using namespace std;

using LL = long long;
using Edge = pair<int, LL>;  // {目标点, 边权}

class Dijkstra {
public:
    explicit Dijkstra(int n) : graph(n), parent(n, -1) {}

    void addDirectedEdge(int u, int v, LL weight) {
        graph[u].push_back({v, weight});
    }

    void addUndirectedEdge(int u, int v, LL weight) {
        addDirectedEdge(u, v, weight);
        addDirectedEdge(v, u, weight);
    }

    vector<LL> run(int start) {
        const LL inf = numeric_limits<LL>::max();
        vector<LL> dist(graph.size(), inf);

        using QueueItem = pair<LL, int>;
        priority_queue<
            QueueItem,
            vector<QueueItem>,
            greater<QueueItem>
        > pq;

        fill(parent.begin(), parent.end(), -1);
        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [currentDist, u] = pq.top();
            pq.pop();

            // 忽略过期的队列记录
            if (currentDist != dist[u]) {
                continue;
            }

            for (const auto& [v, weight] : graph[u]) {
                if (weight < 0) {
                    continue;  // Dijkstra 不支持负权边
                }

                LL newDist = currentDist + weight;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    parent[v] = u;
                    pq.push({newDist, v});
                }
            }
        }

        return dist;
    }

    vector<int> getPath(int start, int end) const {
        vector<int> path;

        if (parent[end] == -1 && start != end) {
            return path;
        }

        for (int v = end; v != -1; v = parent[v]) {
            path.push_back(v);
            if (v == start) {
                break;
            }
        }

        reverse(path.begin(), path.end());
        return path;
    }

private:
    vector<vector<Edge>> graph;
    vector<int> parent;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, start, end;
    cin >> n >> m >> start >> end;

    Dijkstra dijkstra(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        LL weight;
        cin >> u >> v >> weight;
        dijkstra.addUndirectedEdge(u, v, weight);
    }

    vector<LL> dist = dijkstra.run(start);

    const LL inf = numeric_limits<LL>::max();
    if (dist[end] == inf) {
        cout << "No path\n";
        return 0;
    }

    cout << dist[end] << '\n';

    vector<int> path = dijkstra.getPath(start, end);
    for (size_t i = 0; i < path.size(); ++i) {
        if (i != 0) {
            cout << ' ';
        }
        cout << path[i];
    }
    cout << '\n';
}