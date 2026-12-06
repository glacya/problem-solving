// BOJ 2738 - 행렬 덧셈
// 난이도: Bronze III
// 푼 날짜: 2023-10-27
// https://www.acmicpc.net/problem/2738

#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> mat(n, vector<int>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> mat[i][j];
        }
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;
            
            cout << mat[i][j] + x << " ";
        }
        cout << "\n";
    }
}
