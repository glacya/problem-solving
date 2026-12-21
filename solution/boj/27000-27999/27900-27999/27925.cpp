// BOJ 27925 - 인덕션
// 난이도: Gold III
// 푼 날짜: 2023-09-26
// https://www.acmicpc.net/problem/27925

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> dp(1000, 0x7fffffff);
    dp[0] = 0;
    
    for (int i = 1; i <= n; i++) {
        int next;
        cin >> next;
        
        vector<int> ndp(1000, 0x7fffffff);
        
        for (int j = 0; j < 1000; j++) {
            if (dp[j] < 0x7fffffff) {
                int d1 = j / 100;
                int d2 = (j / 10) % 10;
                int d3 = j % 10;
                
                int dist1 = min((d1 - next + 10) % 10, (next - d1 + 10) % 10);
                int dist2 = min((d2 - next + 10) % 10, (next - d2 + 10) % 10);
                int dist3 = min((d3 - next + 10) % 10, (next - d3 + 10) % 10);
                
                int i1 = j % 100 + next * 100;
                int i2 = j / 100 * 100 + j % 10 + next * 10;
                int i3 = j / 10 * 10 + next;
                
                ndp[i1] = min(ndp[i1], dp[j] + dist1);
                ndp[i2] = min(ndp[i2], dp[j] + dist2);
                ndp[i3] = min(ndp[i3], dp[j] + dist3);
            }
        }
        dp = ndp;
    }
    
    int min_dist = 0x7fffffff;
    for (int i = 0; i < 1000; i++) {
        min_dist = min(min_dist, dp[i]);
    }
    cout << min_dist;
}
