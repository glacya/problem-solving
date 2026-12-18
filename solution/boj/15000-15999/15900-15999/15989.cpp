// BOJ 15989 - 1, 2, 3 더하기 4
// 난이도: Gold V
// 푼 날짜: 2023-12-08
// https://www.acmicpc.net/problem/15989

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    vector<ll> dp(10001);
    dp[0] = 1;
    
    for (int j = 1; j <= 3; j++) {
        for (int i = 1; i <= 10000; i++) {
            if (i - j >= 0) {
                dp[i] += dp[i - j];
            }
        }
    }
    
    int t, n;
    cin >> t;
    
    while (t--) {
        cin >> n;
        cout << dp[n] << "\n";
    }
}
