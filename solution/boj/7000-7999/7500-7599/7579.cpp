// BOJ 7579 - 앱
// 난이도: Gold III
// 푼 날짜: 2023-11-11
// https://www.acmicpc.net/problem/7579

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<int> memory(n);
    vector<int> cost(n);
    
    for (int i = 0; i < n; i++) cin >> memory[i];
    for (int i = 0; i < n; i++) cin >> cost[i];
    
    vector<int> dp(10001);
    
    for (int i = 0; i < n; i++) {
        vector<int> ndp(10001);
        
        int mem = memory[i];
        int c = cost[i];
        for (int j = 0; j <= 10000; j++) {
            ndp[j] = dp[j];
            
            if (j >= c) {
                ndp[j] = max(ndp[j], dp[j - c] + mem);
            }
        }
        
        dp = ndp;
    }
    
    for (int i = 0; i <= 10000; i++) {
        if (dp[i] >= m) {
            cout << i;
            break;
        }
    }
}
