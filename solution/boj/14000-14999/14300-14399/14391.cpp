// BOJ 14391 - 종이 조각
// 난이도: Gold III
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/14391

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<vector<int>> arr;
int max_score = 0;
int n, m;

void backtrack(int bm, int score, int x, int y) {
    if (x == n) {
        max_score = max(max_score, score);
        return;
    }
    
    int nx = x;
    int ny = y + 1;
    
    if (ny == m) {
        ny = 0;
        nx++;
    }
    
    if ((1 << (x * m + y)) & bm) {
        backtrack(bm, score, nx, ny);
    }
    else {
        // expand to right
        int ybm = bm;
        int ys = 0;
        for (int i = y; i < m; i++) {
            if (!(ybm & (1 << (i + x * m)))) {
                ybm |= (1 << (i + x * m));
                ys = ys * 10 + arr[x][i];
                backtrack(ybm, score + ys, nx, ny);
            }
            else break;
        }
        
        // expand to down
        int xbm = bm;
        int xs = 0;
        for (int i = x; i < n; i++) {
            if (!(xbm & (1 << (y + i * m)))) {
                xbm |= (1 << (y + i * m));
                xs = xs * 10 + arr[i][y];
                backtrack(xbm, score + xs, nx, ny);
            }
        }
    }
}

int main() {
    fastio;
    
    cin >> n >> m;
    
    arr = vector<vector<int>>(n, vector<int>(m));
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (int j = 0; j < m; j++) {
            arr[i][j] = s[j] - '0';
        }
    }
    
    backtrack(0, 0, 0, 0);
    cout << max_score;
}
