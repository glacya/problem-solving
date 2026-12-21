// BOJ 29153 - 성게 밭
// 난이도: Platinum III
// 푼 날짜: 2023-09-14
// https://www.acmicpc.net/problem/29153

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<vector<int>> edges;
vector<set<int>> bodyedges;
vector<bool> visited;
vector<bool> is_male;
vector<int> male;
vector<int> female;

void mark_vertex(int v, bool ml) {
    is_male[v] = ml;
    // cout << "Marked " << v << " = " << ml << "\n";
    for (int c: bodyedges[v]) {
        if (!visited[c]) {
            visited[c] = true;
            mark_vertex(c, !ml);
        }
    }
}

bool bi_match(int v) {
    visited[v] = true;
    for (int c: bodyedges[v]) {
        if (female[c] < 0 || (!visited[female[c]] && bi_match(female[c]))) {
            male[v] = c;
            female[c] = v;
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
    bodyedges = vector<set<int>>(n + 1);
    visited = vector<bool>(n + 1);
    is_male = vector<bool>(n + 1);
    male = vector<int>(n + 1, -1);
    female = vector<int>(n + 1, -1);
    
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        
        edges[a].push_back(b);
        edges[b].push_back(a);
    }
    
    int bodyroot = -1;
    int urchin = 0;
    int matches = 0;
    
    for (int i = 1; i <= n; i++) {
        if (edges[i].size() >= 3) {
            if (bodyroot < 0) bodyroot = i;
            urchin++;
        }
        else if (edges[i].size() == 2) {
            bodyedges[edges[i][0]].insert(edges[i][1]);
            bodyedges[edges[i][1]].insert(edges[i][0]);
        }
    }
    
    for (int i = 1; i <= n; i++) {
        if (edges[i].size() >= 3 && !visited[i]) {
            visited[i] = true;
            mark_vertex(i, true);
        }
    }
    
    for (int i = 1; i <= n; i++) {
        if (is_male[i] && male[i] < 0) {
            // cout << "Neighbors of " << i << ": " << bodyedges[i].size() << "\n";
            visited = vector<bool>(n + 1, false);
            
            if (bi_match(i)) matches++;
        }
    }
    
    // for (int i = 1; i <= n; i++) {
    //     if (is_male[i] && male[i] >= 0) {
    //         cout << i << " => " << male[i] << "\n";
    //     }
    // }
    
    cout << urchin - matches;
    
    return 0;
}
