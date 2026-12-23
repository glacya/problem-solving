// BOJ 30456 - 바닥수
// 난이도: Bronze I
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30456

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, l;
    cin >> n >> l;
    
    cout << string(l - 1, '1') << n;
}
