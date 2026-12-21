// BOJ 24059 - Function
// 난이도: Gold II
// 푼 날짜: 2023-06-21
// https://www.acmicpc.net/problem/24059

#include <iostream>
#include <vector>

using namespace std;
typedef unsigned long long ll;

ll pow(ll base, ll p, ll mod) {
    ll x = p;
    ll res = 1;
    ll fr = base;
    
    if (base % mod == 0) return 0;
    
    while (x) {
        if (x % 2) res = (res * fr) % mod;
        fr = (fr * fr) % mod;
        x /= 2;
    }
    return res;
}

int main()
{
    int N;
    cin >> N;
    
    vector<ll> a(N + 1);
    
    for (int i = 0; i <= N; i++) {
        cin >> a[i];
    }
    
    ll mod;
    cin >> mod;
    
    if (N == 0) {
        cout << a[0] % mod;
    }
    else if (N == 1) {
        cout << pow(a[1], a[0], mod);
    }
    else {
        ll f1 = pow(a[1], a[0], mod - 1ll);
        cout << pow(a[2], f1, mod);
    }

    return 0;
}
