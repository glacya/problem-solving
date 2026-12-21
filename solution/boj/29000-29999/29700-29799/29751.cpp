// BOJ 29751 - 삼각형
// 난이도: Bronze V
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29751

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    double w, h;
    cin >> w >> h;
    
    cout << fixed;
    cout.precision(1);
    cout << w * h / 2.0;
}
