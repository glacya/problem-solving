// BOJ 5214 - 환승
// 난이도: Gold II
// 푼 날짜: 2023-10-06
// https://www.acmicpc.net/problem/5214

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, k, m;
    cin >> n >> k >> m;
    
    vector<bool> visited(n + 1);
    vector<vector<int>> tubes(n + 1);
    vector<vector<int>> tube_info(m, vector<int>(k));
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            
            tubes[x].push_back(i);
            tube_info[i][j] = x;
        }
    }
    
    // for (int i = 1; i <= n; i++) {
    //     cout << "Tube of " << i << ": ";
    //     for (int x: tubes[i]) {
    //         cout << x << " ";
    //     }
    //     cout << "\n";
    // }
    
    // for (int i = 0; i < m; i++) {
    //     cout << "Tube " << i << " contains: ";
    //     for (int x: tube_info[i]) {
    //         cout << x << " ";
    //     }
    //     cout << "\n";
    // }
    
    visited[1] = true;
    queue<int> q;
    q.push(1);
    
    vector<bool> set_visited(m);
    vector<int> dist(n + 1, 1e7);
    dist[1] = 1;
    
    // cout << "BFS Start\n";
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        // cout << "Dealing " << v << "\n";
        
        for (int t: tubes[v]) {
            if (!set_visited[t]) {
                // cout << "Visiting set " << t << "\n";
                set_visited[t] = true;
                for (int x: tube_info[t]) {
                    if (!visited[x]) {
                        // cout << "Adding vertex " << x << "\n";
                        visited[x] = true;
                        q.push(x);
                        dist[x] = min(dist[x], dist[v] + 1);
                    }
                }
            }
        }
    }
    
    if (dist[n] >= 1e7) cout << -1;
    else cout << dist[n];
}
