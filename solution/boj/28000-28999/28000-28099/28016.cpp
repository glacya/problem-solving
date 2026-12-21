// BOJ 28016 - 경품 추첨
// 난이도: Gold II
// 푼 날짜: 2023-10-09
// https://www.acmicpc.net/problem/28016

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<bool>> nail(n, vector<bool>(m));
    vector<vector<xll>> dp(n, vector<xll>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;
            
            if (x == 2) {
                xll mul = (xll) 1;
                for (int i = 0; i <= n; i++) {
                    mul *= (xll) 2;
                }
                
                dp[i][j] = mul;
            }
            
            nail[i][j] = (x % 2 == 1);
        }
    }
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            if (dp[i][j] == 0) continue;
            
            // cout << "On " << i << ", " << j << "\n";
            
            if (nail[i + 1][j]) {
                if (!nail[i][j - 1] && !nail[i + 1][j - 1]) {
                    dp[i + 1][j - 1] = dp[i + 1][j - 1] + dp[i][j] / 2;
                }
                
                if (!nail[i][j + 1] && !nail[i + 1][j + 1]) {
                    dp[i + 1][j + 1] = dp[i + 1][j + 1] + dp[i][j] / 2;
                }
            }
            else {
                dp[i + 1][j] = dp[i + 1][j] + dp[i][j];
            }
        }
    }
    
    xll m1 = 0;
    int ans = -1;
    for (int j = 0; j < m; j++) {
        if (m1 < dp[n - 1][j]) {
            m1 = dp[n - 1][j];
            ans = j;
        }
    }
    cout << ans;
}
