#pragma once

#include <vector>
#include <algorithm>
#include <cmath>
#include <functional>

namespace algo_combo {

// ============ 基础莫队查询结构 ============
struct MoQuery {
    int l, r, idx;
    int block; // 所属块编号
};

// ============ 基础莫队算法 ============
// 需要用户提供 add(pos) / remove(pos) / getAnswer() 函数
// 返回每个查询的答案（按原始顺序）
inline std::vector<long long> moAlgorithm(
    int n,
    const std::vector<MoQuery>& queries,
    const std::function<void(int)>& add,
    const std::function<void(int)>& remove,
    const std::function<long long()>& getAnswer)
{
    int q = (int)queries.size();
    int blockSize = std::max(1, (int)(n / std::sqrt(q)));
    auto sorted = queries;
    for (auto& qu : sorted)
        qu.block = qu.l / blockSize;
    std::sort(sorted.begin(), sorted.end(), [](const MoQuery& a, const MoQuery& b) {
        if (a.block != b.block) return a.block < b.block;
        return (a.block & 1) ? (a.r > b.r) : (a.r < b.r);
    });
    std::vector<long long> ans(q);
    int curL = 0, curR = -1;
    for (auto& qu : sorted) {
        while (curL > qu.l) add(--curL);
        while (curR < qu.r) add(++curR);
        while (curL < qu.l) remove(curL++);
        while (curR > qu.r) remove(curR--);
        ans[qu.idx] = getAnswer();
    }
    return ans;
}

// ============ 带修莫队查询结构 ============
struct MoQueryWithUpdate {
    int l, r, time, idx;
    int block_l, block_r;
};

struct UpdateOp {
    int pos;
    long long old_val, new_val;
};

// ============ 带修莫队算法 ============
inline std::vector<long long> moWithUpdate(
    int n,
    const std::vector<MoQueryWithUpdate>& queries,
    const std::vector<UpdateOp>& updates,
    const std::function<void(int)>& add,
    const std::function<void(int)>& remove,
    const std::function<void(int, long long)>& applyUpdate,
    const std::function<long long()>& getAnswer)
{
    int q = (int)queries.size();
    int ucnt = (int)updates.size();
    int blockSize = std::max(1, (int)std::ceil(std::pow(n, 2.0 / 3.0)));
    auto sorted = queries;
    for (auto& qu : sorted) {
        qu.block_l = qu.l / blockSize;
        qu.block_r = qu.r / blockSize;
    }
    std::sort(sorted.begin(), sorted.end(), [](const MoQueryWithUpdate& a, const MoQueryWithUpdate& b) {
        if (a.block_l != b.block_l) return a.block_l < b.block_l;
        if (a.block_r != b.block_r) return a.block_r < b.block_r;
        return a.time < b.time;
    });
    std::vector<long long> ans(q);
    int curL = 0, curR = -1, curT = 0;
    for (auto& qu : sorted) {
        while (curT < qu.time) {
            if (updates[curT].pos >= curL && updates[curT].pos <= curR) {
                remove(updates[curT].pos);
                applyUpdate(updates[curT].pos, updates[curT].new_val);
                add(updates[curT].pos);
            } else {
                applyUpdate(updates[curT].pos, updates[curT].new_val);
            }
            ++curT;
        }
        while (curT > qu.time) {
            --curT;
            if (updates[curT].pos >= curL && updates[curT].pos <= curR) {
                remove(updates[curT].pos);
                applyUpdate(updates[curT].pos, updates[curT].old_val);
                add(updates[curT].pos);
            } else {
                applyUpdate(updates[curT].pos, updates[curT].old_val);
            }
        }
        while (curL > qu.l) add(--curL);
        while (curR < qu.r) add(++curR);
        while (curL < qu.l) remove(curL++);
        while (curR > qu.r) remove(curR--);
        ans[qu.idx] = getAnswer();
    }
    return ans;
}

} // namespace algo_combo
