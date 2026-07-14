#pragma once

#include <vector>
#include <queue>
#include <deque>
#include <climits>
#include <utility>

namespace algo_combo {

// ============ 网格 BFS 最短距离 ============
inline int shortestPathGrid(
    const std::vector<std::vector<int>>& grid,
    int sx, int sy, int tx, int ty)
{
    int m = (int)grid.size(), n = (int)grid[0].size();
    std::vector<std::vector<int>> dist(m, std::vector<int>(n, -1));
    std::queue<std::pair<int, int>> q;
    if (grid[sx][sy] == 0) { dist[sx][sy] = 0; q.push({sx, sy}); }
    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        if (x == tx && y == ty) return dist[x][y];
        for (auto& d : dirs) {
            int nx = x + d[0], ny = y + d[1];
            if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 0 && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    return -1;
}

// ============ 多源 BFS ============
inline std::vector<std::vector<int>> multiSourceBFS(
    const std::vector<std::vector<int>>& grid,
    const std::vector<std::pair<int, int>>& sources)
{
    int m = (int)grid.size(), n = (int)grid[0].size();
    std::vector<std::vector<int>> dist(m, std::vector<int>(n, -1));
    std::queue<std::pair<int, int>> q;
    for (auto& s : sources) {
        dist[s.first][s.second] = 0;
        q.push(s);
    }
    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (auto& d : dirs) {
            int nx = x + d[0], ny = y + d[1];
            if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 0 && dist[nx][ny] == -1) {
                dist[nx][ny] = dist[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    return dist;
}

// ============ 0-1 BFS（边权 0 或 1 的最短路） ============
inline std::vector<int> zeroOneBFS(
    int n,
    const std::vector<std::vector<std::pair<int, int>>>& adj,
    int start)
{
    std::vector<int> dist(n, INT_MAX);
    std::deque<int> dq;
    dist[start] = 0;
    dq.push_front(start);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto& [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else        dq.push_back(v);
            }
        }
    }
    return dist;
}

} // namespace algo_combo
