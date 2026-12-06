// BOJ 6807 - Computer Purchase Return
// 난이도: Gold II
// 푼 날짜: 2023-11-27
// https://www.acmicpc.net/problem/6807

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    int n;
    cin >> n;
    
    vector<vector<int>> cost(t + 1);
    vector<vector<int>> value(t + 1);
    
    for (int i = 0; i < n; i++) {
        int c, v, tp;
        cin >> c >> v >> tp;
        
        cost[tp].push_back(c);
        value[tp].push_back(v);
    }
    
    int b;
    cin >> b;
    
    vector<int> dp(b + 1);
    
    for (int i = 1; i <= t; i++) {
        vector<int> ndp(dp);
        
        int m = cost[i].size();
        
        for (int j = 0; j < m; j++) {
            int c = cost[i][j];
            int v = value[i][j];
            
            for (int k = 0; k + c <= b; k++) {
                ndp[k + c] = max(ndp[k + c], dp[k] + v);
            }
        }
        
        // for (int i = 0; i <= b; i++) {
        //     cout << ndp[i] << " ";
        // }
        // cout << "\n";
        
        dp = ndp;
    }
    
    cout << (dp[b] ? dp[b] : -1);
}
