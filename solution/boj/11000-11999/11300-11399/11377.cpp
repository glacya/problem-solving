// BOJ 11377 - 열혈강호 3
// 난이도: Platinum III
// 푼 날짜: 2023-12-16
// https://www.acmicpc.net/problem/11377

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<vector<int>> capacity(n + m + 3, vector<int>(n + m + 3));
    vector<vector<int>> flow(n + m + 3, vector<int>(n + m + 3));
    
    int sink = n + m + 1;
    int bonus = n + m + 2;
    
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        
        capacity[0][i] = 1;
        capacity[i][0] = 1;
        capacity[bonus][i] = 1;
        capacity[i][bonus] = 0;
        
        for (int j = 0; j < x; j++) {
            int w;
            cin >> w;
            
            capacity[i][n + w] = 1;
            capacity[n + w][i] = 0;
        }
    }
    
    for (int i = 1; i <= m; i++) {
        capacity[n + i][sink] = 1;
        capacity[sink][n + i] = 0;
    }
    
    capacity[0][bonus] = k;
    capacity[bonus][0] = 0;
    
    int work = 0;
    while (1) {
        queue<int> q;
        q.push(0);
        
        vector<int> prev(n + m + 3, -1);
        
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            
            for (int i = 1; i <= bonus; i++) {
                if (prev[i] < 0 && capacity[v][i] - flow[v][i] > 0) {
                    prev[i] = v;
                    q.push(i);
                    
                    if (i == sink) break;
                }
            }
        }
        
        if (prev[sink] < 0) break;
        
        int v = sink;
        int min_flow = 1e9;
        while (prev[v] >= 0) {
            min_flow = min(min_flow, capacity[prev[v]][v] - flow[prev[v]][v]);
            v = prev[v];
        }
        
        v = sink;
        while (prev[v] >= 0) {
            flow[prev[v]][v] += min_flow;
            flow[v][prev[v]] -= min_flow;
            v = prev[v];
        }
        
        work += min_flow;
    }
    
    // for (auto &v: edges) {
    //     for (Edge *e: v) {
    //         delete e;
    //     }
    // }
    
    cout << work;
}
