// BOJ 28251 - 나도리합
// 난이도: Gold III
// 푼 날짜: 2023-09-27
// https://www.acmicpc.net/problem/28251

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<ll> set_sum;
vector<ll> set_power;
vector<ll> parent;

int find_parent(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    if (p1 != p2) {
        parent[p1] = p2;
        set_power[p2] = set_power[p1] + set_power[p2] + set_sum[p1] * set_sum[p2];
        set_sum[p2] = set_sum[p1] + set_sum[p2];
    }
}

int main() {
    fastio;
    
    int n, q;
    cin >> n >> q;
    
    set_sum = vector<ll>(n + 1);
    set_power = vector<ll>(n + 1);
    parent = vector<ll>(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> set_sum[i];
        parent[i] = i;
    }
    
    while (q--) {
        int a, b;
        cin >> a >> b;

        union_parent(a, b);
        cout << set_power[find_parent(a)] << "\n";
    }
}
