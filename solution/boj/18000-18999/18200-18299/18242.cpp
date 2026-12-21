// BOJ 18242 - 네모네모 시력검사
// 난이도: Silver IV
// 푼 날짜: 2026-03-09
// https://www.acmicpc.net/problem/18242

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

#define ll long long

using namespace std;

void solve(int case_num)
{
    int n, m;
    cin >> n >> m;

    vector<string> board(n);

    for (int i = 0; i < n; i++) {
        cin >> board[i];
    }

    int top = 9999999;
    int bottom = -1;
    int left = 9999999;
    int right = -1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (board[i][j] == '#') {
                top = min(top, i);
                bottom = max(bottom, i);
                left = min(left, j);
                right = max(right, j);
            }
        }
    }

    for (int i = top; i <= bottom; i++) {
        if (board[i][left] == '.') {
            cout << "LEFT\n";
            return;
        }

        if (board[i][right] == '.') {
            cout << "RIGHT\n";
            return;
        }
    }

    for (int j = left; j <= right; j++) {
        if (board[top][j] == '.') {
            cout << "UP\n";
            return;
        }

        if (board[bottom][j] == '.') {
            cout << "DOWN\n";
            return;
        }
    }
}

int main()
{
    solve(0);
}
