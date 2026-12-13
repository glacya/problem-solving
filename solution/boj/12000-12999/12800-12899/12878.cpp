// BOJ 12878 - Blocks
// 난이도: Gold II
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/12878

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int mod = 10007;

int power(int p) {
    int r = 1;
    int f = 2;
    while (p) {
        if (p % 2) r = (r * f) % mod;
        f = (f * f) % mod;
        p /= 2;
    }
    return r;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    int x = power(n - 1);
    cout << (x * (x + 1)) % mod;
}
