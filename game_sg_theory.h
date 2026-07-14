#pragma once

#include <vector>
#include <unordered_set>
#include <algorithm>

namespace algo_combo {

// ============ 计算有向图博弈的 SG 值 ============
// 使用记忆化 DFS，graph[u] 为 u 的后继节点列表
inline int calculateSG(int u, const std::vector<std::vector<int>>& graph,
                       std::vector<int>& sg) {
    if (sg[u] != -1) return sg[u];
    std::unordered_set<int> mex;
    for (int v : graph[u])
        mex.insert(calculateSG(v, graph, sg));
    int g = 0;
    while (mex.count(g)) ++g;
    return sg[u] = g;
}

// ============ 计算所有节点的 SG 值 ============
inline std::vector<int> computeAllSG(int n, const std::vector<std::vector<int>>& graph) {
    std::vector<int> sg(n, -1);
    for (int i = 0; i < n; ++i)
        if (sg[i] == -1) calculateSG(i, graph, sg);
    return sg;
}

// ============ Nim 游戏胜负判断 ============
// 返回 true 表示先手必胜
inline bool nimWin(const std::vector<int>& piles) {
    int xorsum = 0;
    for (int p : piles) xorsum ^= p;
    return xorsum != 0;
}

// ============ Sprague-Grundy：多个子游戏 SG 异或 ============
// 返回 true 表示先手必胜
inline bool spragueGrundy(const std::vector<int>& sg_values) {
    int xorsum = 0;
    for (int sg : sg_values) xorsum ^= sg;
    return xorsum != 0;
}

} // namespace algo_combo
