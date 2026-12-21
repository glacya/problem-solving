// BOJ 28474 - 피보나치 서로소
// 난이도: Platinum V
// 푼 날짜: 2023-08-23
// https://www.acmicpc.net/problem/28474

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

ll et(ll x) {
    ll p = 2;
    ll res = x;
    
    int delta = 0;
    if (x == 1) {
        delta = 1;
    }
    
    while (p * p <= x) {
        if (x % p == 0) {
            while (x % p == 0) {
                x /= p;
            }
            res = res * (p - 1) / p;
        }
        p++;
    }
    if (x > 1)
        res = res * (x - 1) / x;
    
    return res - delta;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    while (t--) {
        ll n;
        cin >> n;
        
        ll v = et(n);
        if (n % 2 == 0) {
            v += et(n / 2);
        }
        
        cout << v << "\n";
    }

    return 0;
}
