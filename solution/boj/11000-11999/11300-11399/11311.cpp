// BOJ 11311 - Jug Hard
// 난이도: Gold IV
// 푼 날짜: 2023-12-27
// https://www.acmicpc.net/problem/11311

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int gcd(int x, int y) {
    if (x < y) swap(x, y);
    
    if (x == y) return x;
    if (y == 0) return x;
    if (y == 1) return 1;
    return gcd(y, x % y);
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int a, b, c;
        cin >> a >> b >> c;
        
        cout << (c % gcd(a, b) == 0 ? "Yes\n": "No\n");
    }
}
