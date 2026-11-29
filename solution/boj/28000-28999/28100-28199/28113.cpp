// BOJ 28113 - 정보섬의 대중교통
// 난이도: Bronze V
// 푼 날짜: 2026-11-30
// https://www.acmicpc.net/problem/28113

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, a, b;
    cin >> n >> a >> b;

    
    if (a == b) {
        cout << "Anything";
    }
    else if (a < b) {
        cout << "Bus";
    }
    else {
        cout << "Subway";
    }

    return 0;
}
