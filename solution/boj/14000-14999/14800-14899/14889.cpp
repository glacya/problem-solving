// BOJ 14889 - 스타트와 링크
// 난이도: Silver I
// 푼 날짜: 2023-12-09
// https://www.acmicpc.net/problem/14889

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<vector<int>> arr(n, vector<int>(n));
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> arr[i][j];
    
    int ans = 1e9;
    for (int i = 0; i < (1 << n); i++) {
        if (__builtin_popcount(i) != n / 2) continue;
        
        vector<vector<int>> team(2);
        
        for (int j = 0; j < n; j++) {
            team[((i & (1 << j)) >> j) & 1].push_back(j);
        }
        
        int score[2] = {0, 0};
        for (int t = 0; t < 2; t++) {
            for (int j = 0; j < n / 2; j++) {
                for (int k = 0; k < n / 2; k++) {
                    score[t] += arr[team[t][j]][team[t][k]];
                }
            }
        }
        
        ans = min(ans, abs(score[0] - score[1]));
    }
    
    cout << ans;
}
