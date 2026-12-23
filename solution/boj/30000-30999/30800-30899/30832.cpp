// BOJ 30832 - 트리 재구성하기
// 난이도: Platinum V
// 푼 날짜: 2023-12-18
// https://www.acmicpc.net/problem/30832

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

void dfs(vector<tuple<int, int, int>> &move, vector<vector<int>> &tree, int p, int v) {
    for (int x: tree[v]) {
        if (x != p) {
            if (p > 0) {
                move.push_back(make_tuple(x, v, 1));
            }
            
            dfs(move, tree, v, x);
        }
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<vector<int>> tree1(n + 1);
    vector<vector<int>> tree2(n + 1);
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        tree1[u].push_back(v);
        tree1[v].push_back(u);
    }
    
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        
        tree2[u].push_back(v);
        tree2[v].push_back(u);
    }
    
    vector<tuple<int, int, int>> move1;
    vector<tuple<int, int, int>> move2;
    
    dfs(move1, tree1, 0, 1);
    dfs(move2, tree2, 0, 1);
    
    int v1 = move1.size();
    int v2 = move2.size();
    
    cout << v1 + v2 << "\n";
    for (int i = 0; i < v1; i++) {
        auto [x, y, z] = move1[i];
        cout << x << " " << y << " " << z << "\n";
    }
    
    for (int i = v2 - 1; i >= 0; i--) {
        auto [x, y, z] = move2[i];
        cout << x << " " << z << " " << y << "\n";
    }
}
