// BOJ 17540 - Less Coin Tosses
// 난이도: Gold II
// 푼 날짜: 2023-10-23
// https://www.acmicpc.net/problem/17540

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<ll> base = {0, 1, 2, 2, 4};

ll rec(ll n) {
    if (n <= 4) {
        return base[n];
    }
    
    ll base = 1;
    while (base * 2 < n) {
        base *= 2;
    }
    
    return rec(n - base) * 2;
}

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    cout << rec(n + 1);
}
