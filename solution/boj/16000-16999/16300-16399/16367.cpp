// BOJ 16367 - 티비 쇼 게임
// 난이도: Platinum II
// 푼 날짜: 2023-12-08
// https://www.acmicpc.net/problem/16367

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
    if (v > n) return v - n;
    else return v + n;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    edges = vector<vector<int>>(2 * n + 1);
    vertex_reach = vector<int>(2 * n + 1, -1);
    scc_index = vector<int>(2 * n + 1);
    collected = vector<bool>(2 * n + 1);
    
    for (int i = 0; i < m; i++) {
        int u1, u2, u3;
        char c1, c2, c3;
        cin >> u1 >> c1 >> u2 >> c2 >> u3 >> c3;
        
        if (c1 == 'R') u1 += n;
        if (c2 == 'R') u2 += n;
        if (c3 == 'R') u3 += n;
        
        // cout << u1 << " " << u2 << " " << u3 << " " << ind(u1, n) << " " << ind(u2, n) << " " << ind(u3, n) << "\n";
        
        edges[ind(u1, n)].push_back(u2);
        edges[ind(u2, n)].push_back(u1);
        edges[ind(u1, n)].push_back(u3);
        edges[ind(u3, n)].push_back(u1);
        edges[ind(u2, n)].push_back(u3);
        edges[ind(u3, n)].push_back(u2);
    }
    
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
    
    if (!failed) {
        vector<pair<int, int>> pv(2 * n + 1);
        vector<int> result(n + 1, -1);
        
        for (int i = 1; i <= 2 * n; i++) {
            pv[i] = {scc_index[i], i};
        }
        
        sort(pv.begin(), pv.end());
        
        for (int i = 2 * n; i > 0; i--) {
            int j = pv[i].second;
            
            int v = j > n ? j - n : j;
            bool b = j > n;
            
            if (result[v] == -1) {
                result[v] = (int) b;
            }
        }
        
        for (int i = 1; i <= n; i++) {
            cout << (result[i] ? 'B' : 'R');
        }
    }
    else cout << -1;
}
