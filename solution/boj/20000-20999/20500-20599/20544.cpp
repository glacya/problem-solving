// BOJ 20544 - 공룡게임
// 난이도: Gold IV
// 푼 날짜: 2023-11-30
// https://www.acmicpc.net/problem/20544

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    ll mod = 1e9 + 7;
    vector<ll> dp(n + 1);
    vector<ll> dp1(n + 1);
    dp[0] = 1;
    dp1[0] = 1;
    
    for (int i = 0; i <= n; i++) {
        for (int j = 1; j <= 3; j++) {
            if (i + j <= n) {
                dp[i + j] = (dp[i + j] + dp[i] * (ll) j) % mod;
                dp1[i + j] = (dp1[i + j] + dp1[i]) % mod;
            }
        }
    }
    
    // for (int i = 0; i <= n; i++) {
    //     cout << dp[i] << " ";
    // }
    // cout << "\n";
    // for (int i = 0; i <= n; i++) {
    //     cout << dp1[i] << " ";
    // }
    // cout << "\n";
    
    cout << (dp[n] - dp1[n] + mod) % mod;
}
