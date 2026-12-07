// BOJ 11025 - 요세푸스 문제 3
// 난이도: Platinum V
// 푼 날짜: 2024-01-03
// https://www.acmicpc.net/problem/11025

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    int v = 1;
    
    for (int i = 1; i <= n; i++) {
        // cout << v << " ";
        v = (v + i + k - 1) % i + 1;
    }
    
    cout << v;
}
