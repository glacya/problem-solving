// BOJ 2629 - 양팔저울
// 난이도: Gold III
// 푼 날짜: 2023-12-15
// https://www.acmicpc.net/problem/2629

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    vector<bool> dp(80001, false);
    dp[40000] = true;
    
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        vector<bool> ndp(80001, false);
        int x;
        cin >> x;
        
        for (int j = 0; j <= 80000; j++) {
            if (dp[j]) {
                ndp[j] = true;
                
                if (j + x <= 80000) {
                    ndp[j + x] = true;
                }
                
                if (j - x >= 0) {
                    ndp[j - x] = true;
                }
            }
        }
        
        dp = ndp;
    }
    
    int m;
    cin >> m;
    
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        
        cout << ((dp[x + 40000] || dp[40000 - x]) ? "Y ": "N ");
    }
}
