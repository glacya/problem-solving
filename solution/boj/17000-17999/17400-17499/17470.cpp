// BOJ 17470 - 배열 돌리기 5
// 난이도: Platinum IV
// 푼 날짜: 2026-11-29
// https://www.acmicpc.net/problem/17470

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

class InnerMatrix {
public:
    int id; // 1~4 : Original M1~M4, 5: I, 6: J
    bool T = false;
    int front = 0;
    int back = 0;
    
    InnerMatrix() {}
    InnerMatrix(int id) : id(id) {}
    InnerMatrix(int id, bool t, int front, int back): id(id), T(t), front(front), back(back) {}

    InnerMatrix transpose() {
        return InnerMatrix(this->id, !T, back, front);
    }

    InnerMatrix mul_front() {
        return InnerMatrix(this->id, T, (front + 1) % 2, back);
    }

    InnerMatrix mul_back() {
        return InnerMatrix(this->id, T, front, (back + 1) % 2);
    }
};

class Matrix {
public:
    InnerMatrix value[2][2];

    Matrix() {
        for (int i = 0; i < 4; i++) {
            int x = i / 2;
            int y = i % 2;

            value[x][y] = InnerMatrix(i + 1);
        }
    }

    Matrix(InnerMatrix m1, InnerMatrix m2, InnerMatrix m3, InnerMatrix m4) {
        value[0][0] = m1;
        value[0][1] = m2;
        value[1][0] = m3;
        value[1][1] = m4;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, r;
    cin >> n >> m >> r;

    vector<vector<int>> original(n, vector<int>(m));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> original[i][j];

    Matrix matrix;

    for (int i = 0; i < r; i++) {
        int op;
        cin >> op;

        if (op == 1) {
            matrix = Matrix(
                matrix.value[1][0].mul_front(),
                matrix.value[1][1].mul_front(),
                matrix.value[0][0].mul_front(),
                matrix.value[0][1].mul_front()
            );
        }
        else if (op == 2) {
            matrix = Matrix(
                matrix.value[0][1].mul_back(),
                matrix.value[0][0].mul_back(),
                matrix.value[1][1].mul_back(),
                matrix.value[1][0].mul_back()
            );
        }
        else if (op == 3) {
            matrix = Matrix(
                matrix.value[1][0].transpose().mul_back(),
                matrix.value[0][0].transpose().mul_back(),
                matrix.value[1][1].transpose().mul_back(),
                matrix.value[0][1].transpose().mul_back()
            );
        }
        else if (op == 4) {
            matrix = Matrix(
                matrix.value[0][1].transpose().mul_front(),
                matrix.value[1][1].transpose().mul_front(),
                matrix.value[0][0].transpose().mul_front(),
                matrix.value[1][0].transpose().mul_front()
            );
        }
        else if (op == 5) {
            matrix = Matrix(
                matrix.value[1][0],
                matrix.value[0][0],
                matrix.value[1][1],
                matrix.value[0][1]
            );
        }
        else {
            matrix = Matrix(
                matrix.value[0][1],
                matrix.value[1][1],
                matrix.value[0][0],
                matrix.value[1][0]
            );
        }
    }

    // cout << "Final matrix:\n";

    // for (int i = 0; i < 2; i++) {
    //     for (int j = 0; j < 2; j++) {
    //         InnerMatrix inner = matrix.value[i][j];

    //         cout << "(" << inner.id << ", f = " << inner.front << ", b = " << inner.back << ", Transposed: " << inner.T << ") ";
    //     }
    //     cout << "\n";
    // }

    bool transposed = matrix.value[0][0].T;
    int x_side = transposed ? m : n;
    int y_side = m + n - x_side;

    vector<vector<int>> output(x_side, vector<int>(y_side));

    for (int block = 0; block < 4; block++) {
        int bx = block / 2;
        int by = block % 2;

        InnerMatrix block_matrix = matrix.value[bx][by];

        // cout << format("Block matrix has front = {} and back = {}\n", block_matrix.front, block_matrix.back);

        int block_id = block_matrix.id;
        int src_x_start, src_y_start;
        int dst_x_start = bx * x_side / 2;
        int dst_y_start = by * y_side / 2;

        if (block_id == 1) {
            src_x_start = 0;
            src_y_start = 0;
        }
        else if (block_id == 2) {
            src_x_start = 0;
            src_y_start = m / 2;
        }
        else if (block_id == 3) {
            src_x_start = n / 2;
            src_y_start = 0;
        }
        else {
            src_x_start = n / 2;
            src_y_start = m / 2;
        }

        
        vector<vector<int>> inner_matrix(x_side / 2, vector<int>(y_side / 2));

        for (int i = 0; i < n / 2; i++) {
            for (int j = 0; j < m / 2; j++) {
                int src_x = src_x_start + i;
                int src_y = src_y_start + j;

                if (transposed) {
                    inner_matrix[j][i] = original[src_x][src_y];
                }
                else {
                    inner_matrix[i][j] = original[src_x][src_y];
                }
            }
        }

        if (block_matrix.front > 0) {
            for (int i = 0; i < x_side / 4; i++) {
                for (int j = 0; j < y_side / 2; j++) {
                    swap(inner_matrix[i][j], inner_matrix[x_side / 2 - 1 - i][j]);
                }
            }
        }

        if (block_matrix.back > 0) {
            for (int i = 0; i < x_side / 2; i++) {
                for (int j = 0; j < y_side / 4; j++) {
                    swap(inner_matrix[i][j], inner_matrix[i][y_side / 2 - 1 - j]);
                }
            }
        }

        for (int i = 0; i < x_side / 2; i++) {
            for (int j = 0; j < y_side / 2; j++) {
                output[dst_x_start + i][dst_y_start + j] = inner_matrix[i][j];
            }
        }

        // for (auto &row: inner_matrix) {
        //     for (auto &elem: row) {
        //         cout << elem << " ";
        //     }
        //     cout << "\n";
        // }
    }

    for (auto &row: output) {
        for (auto &elem: row) {
            cout << elem << " ";
        }
        cout << "\n";
    }

    return 0;
}
