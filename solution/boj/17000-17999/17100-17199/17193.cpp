// BOJ 17193 - I Would Walk 500 Miles
// 난이도: Gold II
// 푼 날짜: 2023-12-14
// https://www.acmicpc.net/problem/17193

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

ll a = 2019201913;
ll b = 2019201949;
ll mod = 2019201997;

ll f(const pair<int, int> &p) {
    return (a * (ll) p.first + b * (ll) p.second) % mod;
}

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    cout << f({k - 1, n});
}
