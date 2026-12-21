// BOJ 29758 - 제곱근 수열
// 난이도: Gold III
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29758

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    ll lim = 70001;
    vector<vector<ll>> dp(7, vector<ll>(lim));
    
    dp[1][1] = 1;
    
    for (ll i = 2; i <= 6; i++) {
        for (ll j = 1; j < lim; j++) {
            for (ll k = j * j + 1; k < lim; k++) {
                dp[i][k] += dp[i - 1][j];
            }
        }
    }
    
    while (t--) {
        int n, l;
        cin >> n >> l;
        
        if (l > 6) cout << "0\n";
        else cout << dp[l][n] << "\n";
    }
}
