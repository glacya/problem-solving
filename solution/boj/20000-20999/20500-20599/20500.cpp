// BOJ 20500 - Ezreal 여눈부터 가네 ㅈㅈ
// 난이도: Gold V
// 푼 날짜: 2023-09-07
// https://www.acmicpc.net/problem/20500

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

ll inv(ll x) {
    ll f = x;
    ll r = 1;
    ll p = mod - 2;
    
    while (p) {
        if (p % 2) r = (r * f) % mod;
        f = (f * f) % mod;
        p /= 2;
    }
    return r;
}

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    vector<ll> fac(n);
    
    fac[0] = 1;
    for (ll i = 1; i < n; i++) {
        fac[i] = fac[i - 1] * i;
        fac[i] %= mod;
    }
    
    ll total = 0;
    for (ll k = 0; k < n; k++) {
        if ((2 * n - k) % 3 == 0) {
            ll v = (fac[n - 1] * inv(fac[k])) % mod;
            v = (v * inv(fac[n - 1 - k])) % mod;
            total = (total + v) % mod;
        }
    }
    cout << total;
    
    return 0;
}
