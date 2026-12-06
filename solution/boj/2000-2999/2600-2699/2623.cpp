// BOJ 2623 - 음악프로그램
// 난이도: Gold III
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/2623

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<bool>> edges(n + 1, vector<bool>(n + 1));
    vector<int> indeg(n + 1);
    
    for (int i = 0; i < m; i++) {
        int v;
        cin >> v;
        
        int prev = -1;
        for (int j = 0; j < v; j++) {
            int x;
            cin >> x;
            
            if (j > 0) {
                if (!edges[prev][x]) {
                    indeg[x]++;
                }
                edges[prev][x] = true;
            }
            
            prev = x;
        }
    }
    
    queue<int> q;
    
    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    
    vector<bool> visited(n + 1);
    vector<int> order;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        order.push_back(v);
        
        for (int i = 1; i <= n; i++) {
            if (edges[v][i] && --indeg[i] == 0) {
                q.push(i);
            }
        }
    }
    
    if (order.size() != n) {
        cout << 0;
    }
    else {
        for (int x: order) {
            cout << x << "\n";
        }
    }
}
