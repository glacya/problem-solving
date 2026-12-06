// BOJ 2747 - 피보나치 수
// 난이도: Bronze II
// 푼 날짜: 2023-12-08
// https://www.acmicpc.net/problem/2747

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int dp[2] = {0, 1};
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        int v = dp[1] + dp[0];
        dp[0] = dp[1];
        dp[1] = v;
    }
    
    cout << dp[0];
}
