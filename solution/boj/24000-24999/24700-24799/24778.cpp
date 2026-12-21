// BOJ 24778 - Cracking The Safe
// 난이도: Gold III
// 푼 날짜: 2023-10-19
// https://www.acmicpc.net/problem/24778

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int min_try = 1000000;

void backtrack(vector<vector<int>> &pad, int index, int trials) {
    if (index == 9) {
        int s = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                s += pad[i][j];
            }
        }
        
        if (s == 0) min_try = min(min_try, trials);
        return;
    }
    
    int x = index / 3;
    int y = index % 3;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            pad[x][j] = (pad[x][j] + i) % 4;
            
            if (j != x) {
                pad[j][y] = (pad[j][y] + i) % 4;
            }
        }
        
        if (trials + i <= min_try)
            backtrack(pad, index + 1, trials + i);
            
        for (int j = 0; j < 3; j++) {
            pad[x][j] = (pad[x][j] - i + 4) % 4;
            
            if (j != x) {
                pad[j][y] = (pad[j][y] - i + 4) % 4;
            }
        }
    }
}

int main() {
    fastio;
    
    vector<vector<int>> pad(3, vector<int>(3));
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cin >> pad[i][j];
        }
    }
    
    backtrack(pad, 0, 0);
    
    if (min_try == 1000000) cout << -1;
    else cout << min_try;
}
