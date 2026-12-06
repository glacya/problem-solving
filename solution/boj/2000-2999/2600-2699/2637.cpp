// BOJ 2637 - 장난감 조립
// 난이도: Gold II
// 푼 날짜: 2023-11-30
// https://www.acmicpc.net/problem/2637

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> parts(n + 1, vector<int>(n + 1));
    vector<vector<int>> edges(n + 1, vector<int>(n + 1));
    vector<int> indeg(n + 1);
    
    for (int i = 0; i < m; i++) {
        int x, y, k;
        cin >> x >> y >> k;
        
        edges[y][x] = k;
        indeg[x]++;
    }
    
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) {
            q.push(i);
            parts[i][i] = 1;
        }
    }
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        // cout << "Part " << v << ": ";
        for (int i = 1; i <= n; i++) {
            if (edges[v][i]) {
                for (int j = 1; j <= n; j++) {
                    parts[i][j] += parts[v][j] * edges[v][i];
                }
                
                if (--indeg[i] == 0) q.push(i);
            }
            
            // cout << parts[v][i] << " ";
        }
        // cout << "\n";
    }
    
    for (int i = 1; i <= n; i++) {
        if (parts[n][i]) {
            cout << i << " " << parts[n][i] << "\n";
        }
    }
}
