// BOJ 2316 - 도시 왕복하기 2
// 난이도: Platinum III
// 푼 날짜: 2023-12-16
// https://www.acmicpc.net/problem/2316

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, p;
    cin >> n >> p;
    
    vector<vector<int>> flow(n * 2 + 1, vector<int>(n * 2 + 1));
    vector<vector<int>> capacity(n * 2 + 1, vector<int>(n * 2 + 1));
    
    for (int i = 0; i < p; i++) {
        int u, v;
        cin >> u >> v;
        
        capacity[u + n][v] = 1;
        capacity[v + n][u] = 1;
    }
    
    for (int i = 1; i <= n; i++) {
        capacity[i][i + n] = 1;
    }
    
    int lines = 0;
    while (1) {
        queue<int> q;
        q.push(1 + n);
        
        vector<int> prev(n * 2 + 1, -1);
        prev[1 + n] = 0;
        
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            
            for (int i = 1; i <= n * 2; i++) {
                if (capacity[v][i] - flow[v][i] > 0 && prev[i] < 0) {
                    q.push(i);
                    prev[i] = v;
                    
                    if (i == 2) break;
                }
            }
        }
        
        if (prev[2] < 0) break;
        
        int v = 2;
        while (prev[v] > 0) {
            flow[v][prev[v]] -= 1;
            flow[prev[v]][v] += 1;
            v = prev[v];
        }
        lines++;
    }
    cout << lines;
}
