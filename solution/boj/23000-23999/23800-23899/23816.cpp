// BOJ 23816 - 옷걸이걸이걸이
// 난이도: Gold III
// 푼 날짜: 2023-12-22
// https://www.acmicpc.net/problem/23816

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<int> dp(m + 1, -1);
    vector<int> hooks = {1, 3, 7, 15};
    vector<int> clothes = {1, 2, 4, 0};
    
    dp[0] = 0;
    
    for (int i = 1; i <= n; i++) {
        vector<int> ndp(m + 1, -1);
        
        for (int j = 0; j <= m; j++) {
            if (dp[j] < 0) continue;
            
            ndp[j] = max(ndp[j], dp[j]);
            
            for (int k = 0; k < 4; k++) {
                if (j + hooks[k] <= m) {
                    ndp[j + hooks[k]] = max(ndp[j + hooks[k]], dp[j] + clothes[k]);
                }
            }
        }
        
        // for (int j = 0; j <= m; j++) {
        //     cout << ndp[j] << " ";
        // }
        // cout << "\n";
        
        dp = ndp;
    }
    
    cout << dp[m];
}
