// BOJ 1214 - 쿨한 물건 구매
// 난이도: Platinum V
// 푼 날짜: 2026-12-30
// https://www.acmicpc.net/problem/1214

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int d, p, q;
    cin >> d >> p >> q;

    if (p > q) swap(p, q);

    if (p == q) {
        cout << ((d - 1) / p + 1) * p;
    }
    else {
        if (q > 1000) {
            int qs = d / q + 1;
            int ans = 2e9;

            for (int i = 0; i <= qs; i++) {
                int iv = d - i * q;
                int quot = (iv <= 0) ? 0 : (iv - 1) / p + 1;

                ans = min(ans, i * q + quot * p);

                // cerr << format("p * {} + q * {}\n", quot, i);
            }

            cout << ans;
        }
        else {
            int ans = 2e9;

            for (int i = 0; i <= p; i++) {
                int iv = d - i * q;
                int quot = (iv <= 0) ? 0 : (iv - 1) / p + 1;
                
                ans = min(ans, i * q + quot * p);

                // cerr << format("Pattern {}: mod {} is required\n", i, ((iv % p) + p) % p);
            }

            cout << ans;
        }
    }

    return 0;
}
