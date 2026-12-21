// BOJ 25974 - 거듭제곱의 합 1
// 난이도: Platinum II
// 푼 날짜: 2023-05-10
// https://www.acmicpc.net/problem/25974

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

ll mod = 1e9 + 7;

ll power(ll base, ll x) {
    ll frame = base;
    ll result = 1;
    ll p = x;
    
    while (p > 0) {
        if (p % 2) result = (result * frame) % mod;
        frame = (frame * frame) % mod;
        p /= 2;
    }
    
    return result;
}

ll inv(ll v) {
    return power(v, mod - 2);
}

ll ncr(vector<vector<ll>> &comb, ll n, ll r) {
    if (n == r || r == 0) {
        comb[n][r] = 1;
        return 1;
    }
    
    if (comb[n][r] == 0) {
        comb[n][r] = (ncr(comb, n - 1, r - 1) + ncr(comb, n - 1, r)) % mod;
    }
    return comb[n][r];
}

int main()
{
    ll n, p;
    cin >> n >> p;
    
    vector<ll> sums(p + 1);
    vector<vector<ll>> comb(p + 2, vector<ll>(p + 2));
    
    sums[0] = n;
    for (ll i = 1; i <= p; i++) {
        ll v = (power(n + 1, i + 1) + mod - 1) % mod;
        
        ll terms = 0;        
        for (ll m = 0; m < i; m++) {
            terms += (ncr(comb, i + 1, m) * sums[m]) % mod;
            terms %= mod;
        }
        
        v = (v + mod - terms) % mod;
        sums[i] = (v * inv(i + 1)) % mod;
    }
    
    cout << sums[p];
    
    return 0;
}
