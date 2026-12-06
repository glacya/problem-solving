// BOJ 2695 - 공
// 난이도: Gold II
// 푼 날짜: 2023-11-15
// https://www.acmicpc.net/problem/2695

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int get(vector<vector<int>> &f, int b, int m) {
    if (f[b][m] >= 0) return f[b][m];
    
    int min_value = m;
    for (int i = 1; i <= m; i++) {
        min_value = min(min_value, max(get(f, b, i - 1), get(f, b - 1, m - i)) + 1);
    }
    
    return f[b][m] = min_value;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    vector<vector<int>> f(51, vector<int>(1001, -1));
    
    for (int i = 1; i <= 1000; i++) {
        f[1][i] = i;
    }
    
    for (int i = 1; i <= 50; i++) {
        f[i][0] = 0;
        f[i][1] = 1;
    }
    
    while (t--) {
        int b, m;
        cin >> b >> m;
        
        if (m == 1) {
            cout << "1\n";
            continue;
        }
        
        if (b == 1) {
            cout << m << "\n";
            continue;
        }
        
        cout << get(f, b, m) << "\n";
    }
}
