// BOJ 12869 - 뮤탈리스크
// 난이도: Gold IV
// 푼 날짜: 2023-12-24
// https://www.acmicpc.net/problem/12869

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<vector<int>> hp = {{9, 3, 1}, {9, 1, 3}, {3, 9, 1}, {3, 1, 9}, {1, 9, 3}, {1, 3, 9}};

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> v(3);
    
    for (int i = 0; i < 3; i++) {
        if (i < n) cin >> v[i];
    }
    
    queue<vector<int>> q;
    q.push(v);
    
    vector<vector<vector<int>>> dp(v[0] + 1, vector<vector<int>>(v[1] + 1, vector<int>(v[2] + 1, -1)));
    dp[v[0]][v[1]][v[2]] = 0;
    
    while (!q.empty()) {
        auto val = q.front();
        q.pop();
        
        for (int x = 0; x < 6; x++) {
            vector<int> nv(3);
            
            for (int i = 0; i < 3; i++) {
                nv[i] = max(0, val[i] - hp[x][i]);
            }
            
            if (dp[nv[0]][nv[1]][nv[2]] < 0) {
                dp[nv[0]][nv[1]][nv[2]] = dp[val[0]][val[1]][val[2]] + 1;
                q.push(nv);
            }
        }
    }
    
    cout << dp[0][0][0];
}
