// BOJ 30806 - 교차 집합 크기 합
// 난이도: Platinum IV
// 푼 날짜: 2023-11-26
// https://www.acmicpc.net/problem/30806

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 998244353;
vector<ll> fac;
vector<ll> inv;

ll pw(ll x) {
    ll r = 1;
    ll f = x;
    ll p = mod - 2;
    
    while (p) {
        if (p % 2) r = (r * f) % mod;
        f = (f * f) % mod;
        
        p /= 2;
    }
    
    return r;
}

ll comb(ll n, ll r) {
    if (n < r) return 0;
    
    return (((fac[n] * inv[n - r]) % mod) * inv[r]) % mod;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    map<int, ll> nums;
    fac = vector<ll>(n + 1, 1);
    inv = vector<ll>(n + 1, 1);
    
    for (ll i = 1; i <= n; i++) {
        fac[i] = (fac[i - 1] * i) % mod;
    }
    inv[n] = pw(fac[n]);
    
    for (ll i = n - 1; i >= 0; i--) {
        inv[i] = (inv[i + 1] * (i + 1)) % mod;
    }
    
    for (int i = 0; i < n; i++) {
        int s;
        cin >> s;
        
        for (int j = 0; j < s; j++) {
            int x;
            cin >> x;
            
            nums[x]++;
        }
    }
    
    vector<ll> ans(n + 1);
    for (pair<int, ll> p: nums) {
        ll acc = p.second;
        
        for (ll i = 1; i <= acc; i++) {
            ans[i] = (ans[i] + comb(acc, i)) % mod;
        }
    }
    
    for (int i = 1; i <= n; i++) {
        cout << ans[i] << "\n";
    }
}
