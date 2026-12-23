// BOJ 30625 - 댄스타임
// 난이도: Silver I
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/30625

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 1e9 + 7;

ll power(ll x, ll p) {
    ll r = 1;
    ll f = x;
    
    while (p > 0) {
        if (p % 2) r = (r * f) % mod;
        
        f = (f * f) % mod;
        p /= 2;
    }
    
    return r;
}

int main() {
    fastio;
    
    ll n, m;
    cin >> n >> m;
    
    
    vector<ll> inv(101);
    
    for (ll i = 1; i <= 100; i++) {
        inv[i] = power(i, mod - 2);
    }
    
    ll flaws = 0;
    
    for (ll i = 0; i < n; i++) {
        ll d, t;
        cin >> d >> t;
        
        if (t == 0) {
            flaws++;
        }
    }
    
    ll cases = power(m - 1, n - flaws);
    cases += (m - 1) * flaws * cases + (n - flaws) * power(m - 1, n - flaws - 1);
    
    cases %= mod;
    
    cout << cases;
}
