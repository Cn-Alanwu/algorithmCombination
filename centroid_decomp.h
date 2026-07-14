#pragma once

#include <vector>
#include <algorithm>
#include <utility>
#include <climits>

namespace algo_combo {

class CentroidDecomp {
public:
    int n;
    std::vector<std::vector<std::pair<int,long long>>> g;
    std::vector<int> sz, removed;

    CentroidDecomp(int _n) : n(_n), g(n + 1), sz(n + 1), removed(n + 1, 0) {}

    void addEdge(int u, int v, long long w) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    // Build centroid tree recursively; calls solve() at each centroid
    template <typename F>
    void build(int u, F solve) {
        int cen = findCentroid(u, 0, getSize(u, 0));
        solve(cen);
        removed[cen] = 1;
        for (auto& e : g[cen])
            if (!removed[e.first])
                build(e.first, solve);
    }

    int getSize(int u, int p) {
        sz[u] = 1;
        for (auto& e : g[u])
            if (e.first != p && !removed[e.first])
                sz[u] += getSize(e.first, u);
        return sz[u];
    }

    int findCentroid(int u, int p, int total) {
        for (auto& e : g[u])
            if (e.first != p && !removed[e.first] && sz[e.first] * 2 > total)
                return findCentroid(e.first, u, total);
        return u;
    }

    // Count paths with length <= k through centroid u
    long long countPaths(int u, long long k) {
        std::vector<long long> depths = {0};
        long long ans = 0;
        for (auto& e : g[u]) {
            if (removed[e.first]) continue;
            std::vector<long long> sub;
            collectDepths(e.first, u, e.second, sub);
            std::sort(sub.begin(), sub.end());
            // Count inter-subtree pairs
            int p = (int)sub.size() - 1;
            for (size_t i = 0; i < depths.size(); ++i) {
                while (p >= 0 && depths[i] + sub[p] > k) --p;
                ans += p + 1;
            }
            // Merge sub into depths
            depths.insert(depths.end(), sub.begin(), sub.end());
            std::sort(depths.begin(), depths.end());
        }
        return ans;
    }

private:
    void collectDepths(int u, int p, long long d, std::vector<long long>& out) {
        out.push_back(d);
        for (auto& e : g[u])
            if (e.first != p && !removed[e.first])
                collectDepths(e.first, u, d + e.second, out);
    }
};

} // namespace algo_combo
