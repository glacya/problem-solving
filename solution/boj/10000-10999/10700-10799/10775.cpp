// BOJ 10775 - 공항
// 난이도: Gold II
// 푼 날짜: 2023-10-05
// https://www.acmicpc.net/problem/10775

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> parent;

int find_parent(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p2] = p1;
}

int main() {
    fastio;
    
    int g, p;
    cin >> g >> p;
    
    parent = vector<int>(g + 1);
    for (int i = 1; i <= g; i++) {
        parent[i] = i;
    }
    
    for (int i = 0; i < p; i++) {
        int gate;
        cin >> gate;
        
        if (find_parent(gate) == 0) {
            cout << i;
            return 0;
        }
        union_parent(gate, find_parent(gate) - 1);
    }
    cout << p;
}
