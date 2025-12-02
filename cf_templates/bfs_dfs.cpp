
#include <bits/stdc++.h>
using namespace std;

const int DX[4] = {1, -1, 0, 0};
const int DY[4] = {0, 0, 1, -1};

vector<vector<int>> bfs_grid(const vector<string>& grid, pair<int, int> src, char blocked = '#') {
    int n = (int)grid.size();
    int m = n ? (int)grid[0].size() : 0;
    vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
    auto [sx, sy] = src;
    if (sx < 0 || sy < 0 || sx >= n || sy >= m || grid[sx][sy] == blocked) return dist;

    queue<pair<int, int>> q;
    dist[sx][sy] = 0;
    q.push(src);
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        for (int dir = 0; dir < 4; ++dir) {
            int nx = x + DX[dir], ny = y + DY[dir];
            if (nx < 0 || ny < 0 || nx >= n || ny >= m) continue;
            if (grid[nx][ny] == blocked || dist[nx][ny] != INT_MAX) continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    return dist;
}

vector<int> dfs_components(const vector<vector<int>>& adj) {
    int n = (int)adj.size();
    vector<char> vis(n, 0);
    vector<int> comp_id(n, -1);
    int cid = 0;
    for (int start = 0; start < n; ++start) {
        if (vis[start]) continue;
        vector<int> st = {start};
        vis[start] = 1;
        comp_id[start] = cid;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    comp_id[v] = cid;
                    st.push_back(v);
                }
            }
        }
        ++cid;
    }
    return comp_id;
}
