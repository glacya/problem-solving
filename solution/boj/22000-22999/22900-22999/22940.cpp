// BOJ 22940 - 선형 연립 방정식
// 난이도: Platinum V
// 푼 날짜: 2023-03-25
// https://www.acmicpc.net/problem/22940

#include <iostream>
#include <vector>

using namespace std;

typedef long double ll;

vector<ll> multiple(vector<ll> row, ll k) {
    vector<ll> new_row;
    for (ll e: row) {
        new_row.push_back(e * k);
    }
    return new_row;
}

vector<ll> add(vector<ll> row1, vector<ll> row2) {
    vector<ll> new_row;
    for (int i = 0; i < row1.size(); i++) {
        new_row.push_back(row1[i] + row2[i]);
    }
    return new_row;
}

vector<ll> solve_system(vector<vector<ll>> matrix) {
    int N = matrix.size();
    vector<ll> solution(N);
    
    for (int i = 0; i < N; i++) {
        if (matrix[i][i] == 0) {
            for (int j = i + 1; j < N; j++) {
                if (matrix[j][i] != 0) {
                    auto temp_row = matrix[i];
                    matrix[i] = matrix[j];
                    matrix[j] = temp_row;
                    break;
                }
            }
        }
        
        ll leading_pivot_value = matrix[i][i];
        
        matrix[i] = multiple(matrix[i], 1.0 / leading_pivot_value);
        
        for (int j = i + 1; j < N; j++) {
            // ll leading_lower_value = matrix[j][i];
            // matrix[j] = add(multiple(matrix[j], leading_pivot_value),
            //                 multiple(matrix[i], -leading_lower_value));
            matrix[j] = add(matrix[j], multiple(matrix[i], -matrix[j][i]));
        }
    }
    
    // for (auto v: matrix) {
    //     for (ll s: v) {
    //         cout << s << " ";
    //     }
    //     cout << endl;
    // }
    
    for (int i = N - 1; i >= 0; i--) {
        ll rhs = matrix[i][N];
        for (int j = N - 1; j > i; j--) {
            rhs -= matrix[i][j] * solution[j];
        }
        solution[i] = rhs / matrix[i][i];
    }
    return solution;
}

int main() {
    int N;
    cin >> N;
    
    vector<vector<ll>> matrix;
    
    for (int i = 0; i < N; i++) {
        vector<ll> row(N + 1);
        for (int j = 0; j < N + 1; j++) {
            cin >> row[j];
        }
        matrix.push_back(row);
    }
    vector<ll> solution = solve_system(matrix);
    for (ll s: solution) {
        cout << s << " ";
    }
    return 0;
}
