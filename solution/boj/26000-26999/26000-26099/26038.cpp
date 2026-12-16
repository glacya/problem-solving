// BOJ 26038 - 지수 · 로그와 테일러 다항식(Small)
// 난이도: Platinum III
// 푼 날짜: 2026-12-16
// https://www.acmicpc.net/problem/26038

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

constexpr ll mod = 998244353;

int n;

ll exp_mod(ll x) {
    ll output = 1;
    ll power = x;

    ll e = mod - 2;

    while (e) {
        if (e & 1) {
            output = (output * power) % mod;
        }

        power = (power * power) % mod;
        e >>= 1;
    }

    return output;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    vector<ll> a(n + 1);

    for (int i = 0; i <= n; i++) {
        cin >> a[i];
    }

    // ln(P(x) + 1)
    a[0] = 1;
    vector<ll> ln_b(n + 1);

    for (int degree = 0; degree < n; degree++) {
        ll degree_sum = 0;
        for (int i = 0; i <= degree; i++) {
            int ai = degree - i;
            int bi = i + 1;

            if (i == degree) {
                ln_b[bi] = ((ll) degree + 1) * a[degree + 1] - degree_sum;
                ln_b[bi] = (ln_b[bi] % mod + mod) % mod;
                ln_b[bi] = (ln_b[bi] * exp_mod(degree + 1)) % mod;
            }
            else {
                degree_sum += (a[ai] * ln_b[bi]) % mod * (ll) bi;
                degree_sum %= mod;
            }
        }
    }
    a[0] = 0;

    cout << "0 ";
    for (int i = 1; i <= n; i++) {
        cout << ln_b[i] << " ";
    }

    cout << "\n";

    vector<ll> exp_b(n + 1);
    exp_b[0] = 1;

    for (int degree = 0; degree < n; degree++) {
        ll degree_sum = 0;
        for (int i = 0; i <= degree; i++) {
            int ai = degree - i + 1;
            int bi = i;

            degree_sum += (((ll) ai * a[ai]) % mod) * exp_b[bi];
            degree_sum %= mod;

            if (i == degree) {
                exp_b[degree + 1] = (degree_sum * exp_mod(degree + 1)) % mod;
            }
        }
    }

    cout << "0 ";
    for (int i = 1; i <= n; i++) {
        cout << exp_b[i] << " ";
    }

    return 0;
}
