// BOJ 14847 - 수열과 변환
// 난이도: Platinum V
// 푼 날짜: 2025-02-08
// https://www.acmicpc.net/problem/14847

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

ll modded_power(ll base, ll power) {
    ll value = 1;
    ll b = base;
    ll p = power;

    while (p > 0) {
        if (p & 1) value = (value * b) % mod;

        b = (b * b) % mod;
        p /= 2;
    }

    return value;
}

int main() {
    fastio;

    int t;
    cin >> t;
    
    while (t--) {
        ll n, m, q, k;
        cin >> n >> m >> q >> k;

        if (m - 1 < q) {
            cout << "0\n";
            continue;
        }

        ll c = m - q;
        ll v1 = modded_power(q + 1, n);
        ll v2 = modded_power(q, n);
        ll v3 = modded_power(q - 1, n);

        ll added = (v1 + 2ll * (mod - v2) + v3) % mod;

        ll result = (c * added) % mod;
        cout << result << "\n";
    }
}
