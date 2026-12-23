// BOJ 30882 - Pay2Win
// 난이도: Platinum V
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30882

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

ll gcd(ll a, ll b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    int n, k, h;
    cin >> n >> k >> h;
    
    vector<ll> dp(n + 1, 1e18);
    vector<tuple<int, int, ll>> pattern(k);
    
    for (int i = 0; i < k; i++) {
        int u, v;
        ll x;
        cin >> u >> v >> x;
        
        pattern[i] = make_tuple(u, v, x);
    }
    
    dp[n] = 0;
    for (int i = k - 1; i >= 0; i--) {
        int u, v;
        ll x;
        tie(u, v, x) = pattern[i];
        
        ll du = min(dp[v], dp[u] + x);
        ll dv = min(dp[u], dp[v] + x);
        
        dp[u] = du;
        dp[v] = dv;
    }
    
    ll max_cost = 0;
    for (int i = 1; i <= n; i++) {
        if (dp[i] == 1e18) continue;
        
        max_cost = max(max_cost, dp[i]);
    }
    
    cout << max_cost + (ll) (h - 1) * dp[n];
}
