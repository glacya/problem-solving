// BOJ 4375 - 1
// 난이도: Silver III
// 푼 날짜: 2024-01-17
// https://www.acmicpc.net/problem/4375

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    while (cin >> n) {
        int d = 1 % n;
        int r = d;
        int x = 1;
        while (d > 0) {
            r = (r * 10) % n;
            d = (d + r) % n;
            x++;
        }
        
        cout << x << "\n";
    }
}
