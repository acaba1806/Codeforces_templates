
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll INF64 = (ll)4e18;

struct WeightedGraph {
    int n;
    vector<vector<pair<int, int>>> adj;

    explicit WeightedGraph(int n = 0) : n(n), adj(n) {}

    void add_edge(int u, int v, int w, bool undirected = false) {
        if (u < 0 || v < 0 || u >= n || v >= n) return;
        adj[u].push_back({v, w});
        if (undirected) adj[v].push_back({u, w});
    }

    vector<ll> dijkstra(int src) const {
        vector<ll> dist(n, INF64);
        if (src < 0 || src >= n) return dist;
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        dist[src] = 0;
        pq.push({0, src});
        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d != dist[u]) continue;
            for (auto [v, w] : adj[u]) {
                ll nd = d + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push({nd, v});
                }
            }
        }
        return dist;
    }

    vector<ll> bfs01(int src) const {
        vector<ll> dist(n, INF64);
        if (src < 0 || src >= n) return dist;
        deque<int> dq;
        dist[src] = 0;
        dq.push_front(src);
        while (!dq.empty()) {
            int u = dq.front();
            dq.pop_front();
            for (auto [v, w] : adj[u]) {
                if (w != 0 && w != 1) continue;
                ll nd = dist[u] + w;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    if (w == 0) dq.push_front(v);
                    else dq.push_back(v);
                }
            }
        }
        return dist;
    }
};
