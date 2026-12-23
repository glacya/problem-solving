// BOJ 30876 - Tren del Fin del Mundo
// 난이도: Bronze IV
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30876

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll gcd(ll a, ll b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    int mx = 1e9;
    int my = 1e9;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        
        if (y < my) {
            mx = x;
            my = y;
        }
    }
    
    cout << mx << " " << my;
}
