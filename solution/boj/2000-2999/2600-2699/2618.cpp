// BOJ 2618 - 경찰차
// 난이도: Platinum IV
// 푼 날짜: 2023-12-15
// https://www.acmicpc.net/problem/2618

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int f(pair<int, int> p1, pair<int, int> p2) {
    return abs(p1.first - p2.first) + abs(p1.second - p2.second);
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> dp(1, vector<int>(2, 0));
    vector<pair<int, int>> points(m + 1);
    vector<vector<vector<pair<int, int>>>> prev(m + 1, vector<vector<pair<int, int>>>(m, vector<pair<int, int>>(2)));
    
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        
        points[i] = {u, v};
    }
    
    dp[0] = {f({1, 1}, points[1]), f({n, n}, points[1])};
    prev[1][0] = {{0, 0}, {0, 0}};
    
    for (int i = 2; i <= m; i++) {
        vector<vector<int>> ndp(i, vector<int>(2, 1e9));
        for (int j = 0; j < i; j++) {
            if (j == i - 1) {
                for (int k = 0; k < j; k++) {
                    pair<int, int> p0 = (k == 0) ? make_pair(1, 1) : points[k];
                    pair<int, int> p1 = (k == 0) ? make_pair(n, n) : points[k];
                    
                    if (ndp[j][0] > dp[k][1] + f(p0, points[i])) {
                        ndp[j][0] = dp[k][1] + f(p0, points[i]);
                        prev[i][j][0] = {k, j};
                    }
                    
                    if (ndp[j][1] > dp[k][0] + f(p1, points[i])) {
                        ndp[j][1] = dp[k][0] + f(p1, points[i]);
                        prev[i][j][1] = {j, k};
                    }
                }
            }
            else {
                ndp[j][0] = dp[j][0] + f(points[i], points[i - 1]);
                ndp[j][1] = dp[j][1] + f(points[i], points[i - 1]);
                prev[i][j][0] = {i - 1, j};
                prev[i][j][1] = {j, i - 1};
            }
        }
        
        dp = ndp;
        
        // for (int p = 0; p < 2; p++) {
        //     for (auto v: dp) cout << v[p] << " ";
        //     cout << "\n";
        // }
    }
    
    // for (int i = 1; i <= m; i++) {
    //     for (int p = 0; p < 2; p++) {
    //         for (int j = 0; j < i; j++) {
    //             cout << "(" << prev[i][j][p].first << ", " << prev[i][j][p].second << ")";   
    //         }
    //         cout << "\n";
    //     }
    // }
    
    int minv = 1e9;
    int mx = 1e9;
    int my = 1e9;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < 2; j++) {
            if (minv > dp[i][j]) {
                minv = dp[i][j];
                
                if (j == 0) {
                    mx = m;
                    my = i;
                }
                else {
                    mx = i;
                    my = m;
                }
            }
        }
    }
    cout << minv << "\n";
    // cout << mx << " " << my << "\n";
    
    stack<int> st;
    while (mx != 0 || my != 0) {
        int i, j, k;
        if (mx > my) {
            i = mx;
            j = my;
            k = 0;
            
            st.push(1);
        }
        else {
            i = my;
            j = mx;
            k = 1;
            
            st.push(2);
        }
        
        mx = prev[i][j][k].first;
        my = prev[i][j][k].second;
        
        // cout << mx << " " << my << "\n";
    }
    
    while (!st.empty()) {
        cout << st.top() << "\n";
        st.pop();
    }
}
