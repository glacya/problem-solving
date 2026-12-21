// BOJ 29704 - 벼락치기
// 난이도: Gold V
// 푼 날짜: 2023-09-09
// https://www.acmicpc.net/problem/29704

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n,t;
    cin >> n >> t;
    
    vector<int> days(n);
    vector<int> fee(n);
    
    int fee_sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> days[i] >> fee[i];
        fee_sum += fee[i];
    }
    
    vector<vector<int>> dp(n + 1, vector<int>(t + 1));
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= t; j++) {
            dp[i][j] = dp[i - 1][j];
            
            if (j >= days[i - 1]) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j - days[i - 1]] + fee[i - 1]);
            }
        }
    }
    
    cout << fee_sum - dp[n][t];
    
    return 0;
}
