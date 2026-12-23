// BOJ 30204 - 병영외 급식
// 난이도: Bronze II
// 푼 날짜: 2023-10-07
// https://www.acmicpc.net/problem/30204

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;

    int n, x;
    cin >> n >> x;
    
    int s = 0;
    
    for (int i = 0; i < n; i++) {
        int d;
        cin >> d;
        
        s += d;
    }
    
    cout << (s % x == 0);
}
