#pragma once

#include <vector>
#include <cstdint>

namespace algo_combo {

// ============ 快速幂 ============
inline long long fastPow(long long a, long long b, long long mod) {
    long long res = 1;
    a %= mod;
    while (b) {
        if (b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

// ============ 矩阵类 ============
template<typename T = long long>
class Matrix {
public:
    int rows, cols;
    std::vector<std::vector<T>> mat;
    Matrix(int r, int c) : rows(r), cols(c), mat(r, std::vector<T>(c, 0)) {}
    Matrix(const std::vector<std::vector<T>>& m) : rows((int)m.size()), cols((int)m[0].size()), mat(m) {}
    Matrix operator*(const Matrix& other) const {
        Matrix res(rows, other.cols);
        for (int i = 0; i < rows; ++i)
            for (int k = 0; k < cols; ++k)
                if (mat[i][k] != 0)
                    for (int j = 0; j < other.cols; ++j)
                        res.mat[i][j] += mat[i][k] * other.mat[k][j];
        return res;
    }
    Matrix operator%(long long mod) const {
        Matrix res(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                res.mat[i][j] = mat[i][j] % mod;
        return res;
    }
};

// ============ 矩阵快速幂 ============
inline Matrix<long long> matrixFastPow(Matrix<long long> a, long long b, long long mod) {
    Matrix<long long> res(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) res.mat[i][i] = 1;
    while (b) {
        if (b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

// ============ 斐波那契数列（矩阵加速） ============
inline long long fibonacci(long long n, long long mod = 1000000007) {
    if (n <= 0) return 0;
    if (n == 1 || n == 2) return 1;
    Matrix<long long> base({{1, 1}, {1, 0}});
    auto res = matrixFastPow(base, n - 1, mod);
    return res.mat[0][0] % mod;
}

} // namespace algo_combo
