// BOJ 17574 - Jackpot
// 난이도: Gold III
// 푼 날짜: 2023-11-28
// https://www.acmicpc.net/problem/17574

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

double cal(ll m, ll n, ll d, double f) {
    if (n == d) return 0.0;
    
    double md = (double) m;
    double nd = (double) n;
    double dd = (double) d;
    
    return (md - dd * dd * f * f) / (nd - dd);
}

int main() {
    fastio;
    
    cout << fixed;
    cout.precision(9);
    
    ll n, m;
    double f;
    cin >> n >> m >> f;
    
    ll left = 0;
    ll right = n - 1;
    
    for (int i = 0; i < 100; i++) {
        ll p1 = (left * 2ll + right) / 3;
        ll p2 = (left + right * 2ll) / 3;
        
        double f1 = cal(m, n, p1, f);
        double f2 = cal(m, n, p2, f);
        
        if (f1 < f2) {
            left = p1;
        }
        else {
            right = p2;
        }
    }
    
    // cout << left + 1 << ", " << right << "\n";
    
    cout << max(cal(m, n, left + 1, f), cal(m, n, right, f));
}
