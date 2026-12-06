// BOJ 4700 - Dueling Philosophers Problem
// 난이도: Gold II
// 푼 날짜: 2023-10-18
// https://www.acmicpc.net/problem/4700

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        int n, m;
        cin >> n >> m;
        
        if (n == 0) break;
        
        vector<int> indeg(n + 1);
        vector<vector<int>> edges(n + 1);
        
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            
            edges[u].push_back(v);
            indeg[v]++;
        }
        
        queue<int> q;
        for (int i = 1; i <= n; i++) {
            if (indeg[i] == 0) {
                q.push(i);
            }
        }
        
        bool incons = false;
        bool ambi = false;
        int node_count = 0;
        while (!q.empty()) {
            if (q.size() > 1) ambi = true;
            
            int v = q.front();
            q.pop();
            
            node_count++;
            
            for (int c: edges[v]) {
                indeg[c]--;
                
                if (indeg[c] == 0) {
                    q.push(c);
                }
                else if (indeg[c] < 0) {
                    incons = true;
                    break;
                }
            }
        }
        
        if (node_count != n) {
            incons = true;
        }
        
        if (incons) {
            cout << "0\n";
        }
        else if (ambi) {
            cout << "2\n";
        }
        else {
            cout << "1\n";
        }
    }
}
