// BOJ 2342 - Dance Dance Revolution
// 난이도: Gold III
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/2342

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    vector<int> arr = {0};
    
    while (1) {
        int x;
        cin >> x;
        
        if (x == 0) break;
        
        arr.push_back(x);
    }
    
    int n = arr.size();
    n--;
    
    vector<vector<int>> dp(5, vector<int>(5, 1e9));
    dp[0][0] = 0;
    
    for (int x = 1; x <= n; x++) {
        vector<vector<int>> ndp(5, vector<int>(5, 1e9));
        int inst = arr[x];
        
        for (int i = 0; i < 5; i++) {
            for (int j = i; j < 5; j++) {
                if (dp[i][j] < 1e9) {
                    int ni = -1;
                    int nj = -1;
                    
                    if (i == inst || j == inst) {
                        ni = i;
                        nj = j;
                        
                        ndp[ni][nj] = min(ndp[ni][nj], dp[i][j] + 1);
                    }
                    else {
                        int idiff = abs(inst - i);
                        int jdiff = abs(inst - j);
                        
                        ni = inst;
                        nj = j;
                        
                        if (ni > nj) swap(ni, nj);
                        
                        if (i == 0) {
                            ndp[ni][nj] = min(ndp[ni][nj], dp[i][j] + 2);
                        }
                        else if (idiff == 2) {
                            ndp[ni][nj] = min(ndp[ni][nj], dp[i][j] + 4);
                        }
                        else {
                            ndp[ni][nj] = min(ndp[ni][nj], dp[i][j] + 3);
                        }
                        
                        ni = i;
                        nj = inst;
                        
                        if (ni > nj) swap(ni, nj);
                        
                        if (jdiff == 2) {
                            ndp[ni][nj] = min(ndp[ni][nj], dp[i][j] + 4);
                        }
                        else {
                            ndp[ni][nj] = min(ndp[ni][nj], dp[i][j] + 3);
                        }
                    }
                }
            }
        }
        
        // for (int i = 0; i < 5; i++) {
        //     for (int j = 0; j < 5; j++) {
        //         if (ndp[i][j] == 1e9) cout << "- ";
        //         else cout << ndp[i][j] << " ";
        //     }
        //     cout << "\n";
        // }
        // cout << "\n";
        
        dp = ndp;
    }
    
    int ans = 1e9;
    for (int i = 0; i < 5; i++) {
        for (int j = i; j < 5; j++) {
            ans = min(ans, dp[i][j]);
        }
    }
    cout << ans;
}
