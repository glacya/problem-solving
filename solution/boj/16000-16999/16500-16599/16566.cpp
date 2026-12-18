// BOJ 16566 - 카드 게임
// 난이도: Gold I
// 푼 날짜: 2023-11-11
// https://www.acmicpc.net/problem/16566

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> parent;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p1] = p2;
}

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<int> cards(m);
    parent = vector<int>(m + 1, m);
    
    for (int i = 0; i < m; i++) {
        cin >> cards[i];
        
        parent[i] = i;
    }
    
    sort(cards.begin(), cards.end());
    
    for (int i = 0; i < k; i++) {
        int c;
        cin >> c;
        
        auto it = upper_bound(cards.begin(), cards.end(), c);
        int d = distance(cards.begin(), it);
        
        int out = find(d);
        
        unite(out, out + 1);
        cout << cards[out] << "\n";
    }
}
