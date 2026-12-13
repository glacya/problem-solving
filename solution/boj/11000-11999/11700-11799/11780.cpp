// BOJ 11780 - 플로이드 2
// 난이도: Gold II
// 푼 날짜: 2023-12-09
// https://www.acmicpc.net/problem/11780

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> dist(n + 1, vector<int>(n + 1, 1e9));
    vector<vector<int>> prev(n + 1, vector<int>(n + 1, -1));
    
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        dist[u][v] = min(dist[u][v], w);
        prev[u][v] = u;
    }
    
    for (int i = 1; i <= n; i++) {
        dist[i][i] = 0;
        prev[i][i] = i;
    }
    
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            if (dist[i][k] == 1e9) continue;
            
            for (int j = 1; j <= n; j++) {
                if (dist[k][j] == 1e9) continue;
                
                if (dist[i][j] > dist[i][k] + dist[k][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    // cout << "Updated prev[" << i << "][" << j << "] from " << prev[i][j] << " to " << prev[k][j] << "\n";
                    prev[i][j] = prev[k][j];
                }
            }
        }
    }
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cout << (dist[i][j] == 1e9 ? 0 : dist[i][j]) << " ";
        }
        cout << "\n";
    }
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 1; j <= n; j++) {
    //         cout << prev[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j || dist[i][j] == 1e9) cout << "0\n";
            else {
                int v = j;
                stack<int> st;
                while (v != i) {
                    v = prev[i][v];
                    st.push(v);
                }
                
                cout << st.size() + 1 << " ";
                while (!st.empty()) {
                    cout << st.top() << " ";
                    st.pop();
                }
                cout << j;
                
                cout << "\n";
            }
        }
    }
}
