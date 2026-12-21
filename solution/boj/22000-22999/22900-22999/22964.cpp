// BOJ 22964 - conv1d
// 난이도: Gold III
// 푼 날짜: 2023-10-06
// https://www.acmicpc.net/problem/22964

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

constexpr ll mod = 998244353;

ll power(ll x, ll p) {
    ll r = 1;
    ll f = x;
    
    while (p) {
        if (p % 2) r = (r * f) % mod;
        f = (f * f) % mod;
        p /= 2;
    }
    return r;
}

int main() {
    fastio;
    
    ll n, k, x;
    cin >> n >> k >> x;
    
    ll sum_sq = ((x * (x + 1)) / 2) % mod;
    sum_sq = (sum_sq * sum_sq) % mod;
    
    ll x_mul = power(x, n + k - 2);
    
    ll ans = (x_mul * sum_sq) % mod;
    ans = (ans * k) % mod;
    
    for (ll i = 0; i < n - k + 1; i++) {
        cout << ans << " ";
    }
}
