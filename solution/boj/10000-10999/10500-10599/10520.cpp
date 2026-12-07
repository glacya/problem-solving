// BOJ 10520 - Cent Savings
// 난이도: Gold II
// 푼 날짜: 2023-10-06
// https://www.acmicpc.net/problem/10520

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int rnd(int x) {
    if (x % 10 < 5) return x / 10 * 10;
    else return x / 10 * 10 + 10;
}

int comp(pair<int, int> p) {
    return p.first + rnd(p.second);
}

int main() {
    fastio;
    
    int n, d;
    cin >> n >> d;
    
    vector<int> price(n);
    
    for (int i = 0; i < n; i++)
        cin >> price[i];
    
    vector<vector<pair<int, int>>> dp(n, vector<pair<int, int>>(d + 1, make_pair(1e9, 1e9 + 9)));
    dp[0][0] = make_pair(0, price[0]);
    
    for (int i = 1; i < n; i++) {
        for (int j = 0; j <= d; j++) {
            if (j > 0) {
                auto rt = dp[i - 1][j - 1];
                rt.first += rnd(rt.second);
                rt.second = price[i];
                
                if (comp(dp[i][j]) > comp(rt)) {
                    dp[i][j] = rt;
                }
                else if (comp(dp[i][j]) == comp(rt) && (dp[i][j].second + 5) % 10 > (rt.second + 5) % 10) {
                    dp[i][j] = rt;
                }
            }
            
            auto nt = dp[i - 1][j];
            nt.second += price[i];
            
            if (comp(dp[i][j]) > comp(nt)) {
                dp[i][j] = nt;
            }
            else if (comp(dp[i][j]) == comp(nt) && (dp[i][j].second + 5) % 10 > (nt.second + 5) % 10) {
                dp[i][j] = nt;
            }
            
            // cout << "dp[" << i << "][" << j << "] = " << dp[i][j].first << ", " << dp[i][j].second << "\n";
        }
    }
    
    int ans = 2e9;
    for (int i = 0; i <= d; i++) {
        ans = min(ans, comp(dp[n - 1][i]));
    }
    cout << ans;
}
