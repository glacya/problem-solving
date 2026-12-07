// BOJ 10543 - ZABAVA
// 난이도: Gold I
// 푼 날짜: 2023-10-23
// https://www.acmicpc.net/problem/10543

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    ll n, m, k;
    cin >> n >> m >> k;
    
    vector<ll> freq(m + 1);
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        freq[x]++;
    }
    
    vector<ll> dp(k + 1, 0);
    
    for (ll i = 1; i <= m; i++) {
        if (freq[i] == 0) continue;
        
        vector<ll> ndp(k + 1, 1e15);
        
        for (ll j = 0; j <= k; j++) {
            for (ll prev = 0; prev <= j; prev++) {
                ll d = j - prev;
                
                ll quot = freq[i] / (d + 1);
                ll rem = freq[i] % (d + 1);
                
                ll value = (d + 1) * (quot * (quot + 1)) / 2 + rem * (quot + 1);
                
                ndp[j] = min(dp[prev] + value, ndp[j]);
            }
        }
        
        dp = ndp;
    }
    
    cout << dp[k];
}
