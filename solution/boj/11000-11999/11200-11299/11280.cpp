// BOJ 11280 - 2-SAT - 3
// 난이도: Platinum IV
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/11280

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> v_index;
vector<vector<int>> edges;
vector<bool> collected;
stack<int> st;
vector<int> scc_index;

int x = 0;
int si = 0;

int dfs(int v) {
    v_index[v] = x++;
    st.push(v);
    
    // Record the highest reachable node's v_index.
    int reach_high = v_index[v];
    
    // Check children nodes. 
    for (int c: edges[v]) {
        if (v_index[c] < 0) {
            // Record how high the children can reach.
            reach_high = min(reach_high, dfs(c));
        }
        else if (!collected[c]) {
            reach_high = min(reach_high, v_index[c]);
        }
    }
    
    // The highest reachable node is v, meaning a SCC is found.
    if (reach_high == v_index[v]) {
        while (!st.empty()) {
            int k = st.top();
            st.pop();
            
            collected[k] = true;
            scc_index[k] = si;
            
            if (k == v) {
                break;
            }
        }
        si++;
    }
    
    return reach_high;
}

int main() {
    fastio;
    
    int n, e;
    cin >> n >> e;
    
    edges = vector<vector<int>>(2 * n + 1);
    v_index = vector<int>(2 * n + 1, -1);
    collected = vector<bool>(2 * n + 1);
    scc_index = vector<int>(2 * n + 1);
    
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        
        int nu = (u > 0) ? (u + n) : -u;
        int nv = (v > 0) ? (v + n) : -v;
        
        u = (u > 0) ? u : (-u + n);
        v = (v > 0) ? v : (-v + n);
        
        edges[nu].push_back(v);
        edges[nv].push_back(u);
        
        // cout << nu << "->" << v << "\n";
        // cout << nv << "->" << u << "\n";
    }
    
    for (int i = 1; i <= 2 * n; i++) {
        if (!collected[i]) {
            dfs(i);
        }
    }
    
    for (int i = 1; i <= n; i++) {
        if (scc_index[i] == scc_index[i + n]) {
            cout << "0";
            return 0;
        }
    }
    
    cout << "1";
}
