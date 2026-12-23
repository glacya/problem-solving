// BOJ 30464 - 시간낭비
// 난이도: Gold II
// 푼 날짜: 2023-11-06
// https://www.acmicpc.net/problem/30464

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    vector<vector<int>> dp(n, vector<int>(3, -1));
    dp[0][0] = 0;
    
    for (int i = 0; i < n - 1; i++) {
        if (dp[i][0] >= 0) {
            if (i + arr[i] < n) {
                dp[i + arr[i]][0] = dp[i][0] + 1;
            }
            
            if (i - arr[i] >= 0) {
                dp[i - arr[i]][1] = max(dp[i][0] + 1, dp[i - arr[i]][1]);
            }
        }
    }
    
    for (int i = n - 2; i >= 0; i--) {
        if (dp[i][1] >= 0) {
            if (i - arr[i] >= 0) {
                dp[i - arr[i]][1] = max(dp[i - arr[i]][1], dp[i][1] + 1);
            }
            
            if (i + arr[i] < n) {
                dp[i + arr[i]][2] = dp[i][1] + 1;
            }
        }
    }
    
    for (int i = 0; i < n - 1; i++) {
        if (dp[i][2] >= 0) {
            if (i + arr[i] < n) {
                dp[i + arr[i]][2] = max(dp[i + arr[i]][2], dp[i][2] + 1);
            }
        }
    }
    
    // for (int i = 0; i < n; i++) {
    //     cout << dp[i][0] << " ";
    // }
    // cout << "\n";
    
    // for (int i = 0; i < n; i++) {
    //     cout << dp[i][1] << " ";
    // }
    // cout << "\n";
    
    // for (int i = 0; i < n; i++) {
    //     cout << dp[i][2] << " ";
    // }
    // cout << "\n";
    
    cout << max(dp[n - 1][0], dp[n - 1][2]);
}
