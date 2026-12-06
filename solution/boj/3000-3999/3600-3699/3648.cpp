// BOJ 3648 - 아이돌
// 난이도: Platinum III
// 푼 날짜: 2023-12-08
// https://www.acmicpc.net/problem/3648

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<vector<int>> edges;
vector<int> vertex_reach;
vector<int> scc_index;
vector<bool> collected;
stack<int> st;

int vi = 0;
int si = 0;

int dfs(int v) {
    vertex_reach[v] = vi++;
    st.push(v);
    
    int min_reach = vertex_reach[v];
    
    for (int c: edges[v]) {
        if (vertex_reach[c] < 0) {
            min_reach = min(min_reach, dfs(c));
        }
        else if (!collected[c]) {
            min_reach = min(min_reach, vertex_reach[c]);
        }
    }
    
    if (min_reach == vertex_reach[v]) {
        while (!st.empty()) {
            int t = st.top();
            st.pop();
            
            scc_index[t] = si;
            collected[t] = true;
            
            if (t == v) break;
        }
        si++;
    }
    
    return min_reach;
}

int ind(int v, int n) {
    if (v < 0) return -v + n;
    else return v;
}

int main() {
    fastio;
    
    int n, m;
    while (cin >> n >> m) {
        edges = vector<vector<int>>(2 * n + 1);
        vertex_reach = vector<int>(2 * n + 1, -1);
        scc_index = vector<int>(2 * n + 1);
        collected = vector<bool>(2 * n + 1);
        
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            
            edges[ind(-u, n)].push_back(ind(v, n));
            edges[ind(-v, n)].push_back(ind(u, n));
        }
        
        edges[n + 1].push_back(1);
        
        for (int i = 1; i <= 2 * n; i++) {
            if (!collected[i]) dfs(i);
        }
        
        bool failed = false;
        for (int i = 1; i <= n; i++) {
            if (scc_index[i] == scc_index[i + n]) {
                failed = true;
                break;
            }
        }
        
        cout << (failed ? "no\n" : "yes\n");
    }
}
