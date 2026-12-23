// BOJ 30879 - 저녁 뭐 먹지?
// 난이도: Platinum II
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30879

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<int> v_index;
vector<bool> collected;
stack<int> st;
vector<int> scc_index;

int x = 0;
int si = 0;

int dfs(vector<vector<int>> &edges, int v) {
    v_index[v] = x++;
    st.push(v);
    
    // Record the highest reachable node's v_index.
    int reach_high = v_index[v];
    
    // Check children nodes. 
    for (int c: edges[v]) {
        if (v_index[c] < 0) {
            // Record how high the children can reach.
            reach_high = min(reach_high, dfs(edges, c));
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

bool two_sat(vector<vector<int>> &edges) {
    int e = 100000;
    scc_index = vector<int>(2 * e + 1);
    collected = vector<bool>(2 * e + 1);
    v_index = vector<int>(2 * e + 1, -1);
    st = stack<int>();
    
    x = 0;
    si = 0;
    
    for (int i = 1; i <= 2 * e; i++) {
        if (!collected[i]) {
            dfs(edges, i);
        }
    }
    
    for (int i = 1; i <= e; i++) {
        if (scc_index[i] == scc_index[i + e]) {
            return false;
        }
    }
    
    return true;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    int e = 100000;
    
    vector<pair<int, int>> infos;
    vector<int> queries(1);
    
    while (n--) {
        int t;
        cin >> t;
        
        if (t == 1) {
            int u, v;
            cin >> u >> v;
            
            infos.push_back({u, v});
        }
        else {
            queries.push_back(infos.size());
        }
    }
    
    int left = 0;
    int right = queries.size();
    
    while (left + 1 < right) {
        int mid = (left + right) / 2;
        
        // cout << "Testing " << mid << "..\n";
        vector<vector<int>> edges(e * 2 + 1);
        
        for (int i = 0; i < queries[mid]; i++) {
            auto [u, v] = infos[i];
            
            int nu = (u > 0) ? (u + e) : -u;
            int nv = (v > 0) ? (v + e) : -v;
            
            u = (u > 0) ? u : (-u + e);
            v = (v > 0) ? v : (-v + e);
            
            edges[nu].push_back(v);
            edges[nv].push_back(u);
            
            // cout << "Edge " << nu << " -> " << v << ", " << nv << " -> " << u << "\n";
        }
        
        if (two_sat(edges)) {
            left = mid;
        }
        else {
            right = mid;
        }
    }
    
    for (int i = 1; i < queries.size(); i++) {
        if (i <= left) {
            cout << "YES DINNER\n";
        }
        else {
            cout << "NO DINNER\n";
        }
    }
}
