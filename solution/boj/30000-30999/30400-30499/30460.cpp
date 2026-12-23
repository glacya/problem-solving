// BOJ 30460 - 스위치
// 난이도: Gold V
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30460

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<ll> score(n);
    
    for (int i = 0; i < n; i++) {
        cin >> score[i];
    }
    
    vector<vector<ll>> dp(n, vector<ll>(3));
    dp[0] = {score[0], (ll) -1e18, score[0] * 2};
    
    for (int i = 1; i < n; i++) {
        dp[i][0] = max(dp[i - 1][0] + score[i], dp[i - 1][1] + score[i] * 2);
        dp[i][1] = dp[i - 1][2] + score[i] * 2;
        dp[i][2] = dp[i - 1][0] + score[i] * 2;
        
        // cout << "dp[" << i << "] = " << dp[i][0] << ", " << dp[i][1] << ", " << dp[i][2] << "\n";
    }
    
    cout << max(max(dp[n - 1][0], dp[n - 1][1]), dp[n - 1][2]);
}
