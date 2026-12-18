// BOJ 16195 - 1, 2, 3 더하기 9
// 난이도: Silver I
// 푼 날짜: 2023-12-04
// https://www.acmicpc.net/problem/16195

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    ll mod = 1e9 + 9;
    
    vector<vector<ll>> dp(1001, vector<ll>(1001));
    
    dp[0][0] = 1;
    
    for (int i = 0; i <= 1000; i++) {
        for (int j = 0; j <= 1000; j++) {
            if (dp[i][j] == 0) continue;
            
            for (int k = 1; k <= 3; k++) {
                if (i + k <= 1000) {
                    dp[i + k][j + 1] = (dp[i + k][j + 1] + dp[i][j]) % mod;
                }
            }
        }
    }
    
    for (int i = 0; i <= 1000; i++) {
        for (int j = 1; j <= 1000; j++) {
            dp[i][j] = (dp[i][j] + dp[i][j - 1]) % mod;
        }
    }
    
    int t;
    cin >> t;
    
    while (t--) {
        int n, m;
        cin >> n >> m;
        
        cout << dp[n][m] << "\n";
    }
}
