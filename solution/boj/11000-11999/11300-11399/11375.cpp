// BOJ 11375 - 열혈강호
// 난이도: Platinum IV
// 푼 날짜: 2023-09-14
// https://www.acmicpc.net/problem/11375

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<vector<int>> edges;
vector<int> a;
vector<int> b;
vector<bool> visited;

bool dfs(int v) {
    visited[v] = true;
    for (int c: edges[v]) {
        if (b[c] < 0 || (!visited[b[c]] && dfs(b[c]))) {
            a[v] = c;
            b[c] = v;
            return true;
        }
    }
    return false;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    edges = vector<vector<int>>(n + 1);
    a = vector<int>(n + 1, -1);
    b = vector<int>(m + 1, -1);
    
    for (int i = 1; i <= n; i++) {
        int k;
        cin >> k;
        
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            
            edges[i].push_back(x);
        }
    }
    
    int matches = 0;
    for (int i = 1; i <= n; i++) {
        if (a[i] < 0) {
            visited = vector<bool>(n + 1, false);
            if (dfs(i)) matches++;
        }
    }
    cout << matches;
    
    return 0;
}
