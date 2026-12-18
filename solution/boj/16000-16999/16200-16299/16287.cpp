// BOJ 16287 - Parcel
// 난이도: Platinum V
// 푼 날짜: 2023-12-15
// https://www.acmicpc.net/problem/16287

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int b = 400000;
    
    vector<vector<pair<int, int>>> dp(b + 1);
    
    int w, n;
    cin >> w >> n;
    
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (dp[arr[i] + arr[j]].size() == 3) continue;
            dp[arr[i] + arr[j]].push_back({i, j});
        }
    }
    
    for (int i = max(w - b, 1); i <= w && i <= b; i++) {
        if (!dp[i].empty() && !dp[w - i].empty()) {
            if (dp[i].size() >= 3 || dp[w - i].size() >= 3) {
                cout << "YES";
                return 0;
            }
            else {
                for (int j = 0; j < min(2, (int) dp[i].size()); j++) {
                    for (int k = 0; k < min(2, (int) dp[w - i].size()); k++) {
                        auto [v1, v2] = dp[i][j];
                        auto [w1, w2] = dp[w - i][k];
                        
                        if (v1 != w2 && v1 != w1 && v2 != w1 && v2 != w2) {
                            cout << "YES";
                            return 0;
                        }
                    }
                }
            }
        }
    }
    
    cout << "NO";
}
