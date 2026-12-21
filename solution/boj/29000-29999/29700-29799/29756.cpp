// BOJ 29756 - DDR 체력 관리
// 난이도: Gold IV
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29756

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    int n, k;
    cin >> n >> k;
    
    vector<vector<int>> dp(n + 1, vector<int>(101));
    vector<int> score(n + 1);
    vector<int> hp(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> score[i];
    }
    
    for (int i = 1; i <= n; i++) {
        cin >> hp[i];
    }
    
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= 100; j++) {
            dp[i][j] = dp[i - 1][j];
            
            if (j >= hp[i]) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j - hp[i]] + score[i]);
            }
        }
        
        for (int j = 0; j <= 100; j++) {
            dp[i][max(j - k, 0)] = max(dp[i][max(j - k, 0)], dp[i][j]);
            // cout << dp[i][j] << " ";
        }
        
        for (int j = 100 - k + 1; j <= 100; j++) {
            dp[i][j] = 0;
        }
        
        // cout << "\n";
    }
    
    int m = 0;
    for (int j = 0; j <= 100; j++) {
        m = max(m, dp[n][j]);
    }
    cout << m;
}
