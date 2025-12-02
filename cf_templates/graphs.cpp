
#include <bits/stdc++.h>
using namespace std;

struct Graph {
    int n;
    vector<vector<int>> adj;

    explicit Graph(int n = 0) : n(n), adj(n) {}

    void add_edge(int u, int v, bool undirected = true) {
        if (u < 0 || v < 0 || u >= n || v >= n) return;
        adj[u].push_back(v);
        if (undirected) adj[v].push_back(u);
    }

    vector<int> bfs(int src) const {
        vector<int> dist(n, INT_MAX);
        if (src < 0 || src >= n) return dist;
        queue<int> q;
        dist[src] = 0;
        q.push(src);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (dist[v] != INT_MAX) continue;
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
        return dist;
    }

    vector<int> iterative_dfs(int src) const {
        vector<int> order;
        if (src < 0 || src >= n) return order;
        vector<char> vis(n, 0);
        vector<int> st = {src};
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (vis[u]) continue;
            vis[u] = 1;
            order.push_back(u);
            for (int v : adj[u]) {
                if (!vis[v]) st.push_back(v);
            }
        }
        return order;
    }

    vector<int> topo_sort(bool& is_dag) const {
        vector<int> indeg(n, 0);
        for (int u = 0; u < n; ++u) {
            for (int v : adj[u]) ++indeg[v];
        }
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indeg[i] == 0) q.push(i);
        }
        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (--indeg[v] == 0) q.push(v);
            }
        }
        is_dag = (int)order.size() == n;
        return order;
    }
};
