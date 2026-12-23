// BOJ 30049 - 영업의 신
// 난이도: Gold IV
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/30049

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    // {Sales total, index of worker}
    vector<priority_queue<pair<int, int>>> works(m + 1);
    vector<vector<int>> sales(n + 1, vector<int>(m + 1));
    
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < k; j++) {
            int s, t;
            cin >> s >> t;
            
            works[s].push(make_pair(t, i));
            sales[i][s] = t;
        }
    }
    
    int best_workers = 0;
    vector<int> best(n + 1);
    for (int i = 1; i <= m; i++) {
        if (works[i].empty()) continue;
        auto p = works[i].top();
        
        if (++best[p.second] == k) best_workers++;
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int i, j, v;
        cin >> i >> j >> v;
        
        int prev_top = works[j].top().second;
        
        sales[i][j] += v;
        works[j].push(make_pair(sales[i][j], i));
        
        int new_top = works[j].top().second;
        
        if (best[prev_top]-- == k) {
            best_workers--;
        }
        
        if (++best[new_top] == k) {
            best_workers++;
        }
        
        cout << best_workers << "\n";
    }
    
    return 0;
}
