// BOJ 30048 - 함수 문자열이 너무 많아!!
// 난이도: Gold I
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/30048

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    ll n, e;
    cin >> n >> e;
    
    ll mod = 1e9 + 7;
    
    // dp[i][j] = Length i, Value j
    vector<vector<ll>> dp(n + 1, vector<ll>(501));
    vector<vector<ll>> prefix(n + 1, vector<ll>(501));
    dp[1][0] = 1;
    prefix[1] = vector<ll>(501, 1);
    
    for (ll i = 2; i <= n; i++) {
        for (ll j = 0; j <= i - 1; j++) {
            // g(S)
            if (j > 0) {
                dp[i][j] += dp[i - 1][j - 1];
                dp[i][j] %= mod;
            }
            
            // f(S, T)
            // S = j, T >= j
            for (ll k = j + 1; k < i - j - 1; k++) {
                ll m = i - 1 - k;
                ll val = prefix[m][m - 1];
                
                if (j > 0) val = (val + mod - prefix[m][j - 1]) % mod;
                
                dp[i][j] += (dp[k][j] * val) % mod;
                dp[i][j] %= mod;
            }
            // S > j, T = j
            for (ll k = 1; k < i - j - 2; k++) {
                ll m = i - 1 - k;
                ll val = (prefix[m][m - 1] + mod - prefix[m][j]) % mod;
                dp[i][j] += (dp[k][j] * val) % mod;
                dp[i][j] %= mod;
            }
            
            // cout << "dp[" << i << "][" << j << "] = " << dp[i][j] << "\n";
        }
        
        prefix[i][0] = dp[i][0];
        for (ll j = 1; j <= 500; j++) {
            prefix[i][j] = prefix[i][j - 1] + dp[i][j];
            prefix[i][j] %= mod;
        }
    }
    
    cout << dp[n][e];
    
    return 0;
}
