// BOJ 30206 - 차량 배치
// 난이도: Gold IV
// 푼 날짜: 2023-10-07
// https://www.acmicpc.net/problem/30206

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

constexpr ll mod = 1e9 + 7;

ll power(ll p) {
    ll r = 1;
    ll f = 2;
    
    while (p) {
        if (p % 2) r = (r * f) % mod;
        f = (f * f) % mod;
        p /= 2;
    }
    return r;
}

int main() {
    fastio;

    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> edges(n + 1);
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    
    vector<int> dist(n + 1, 1e8);
    dist[1] = 0;
    
    queue<int> q;
    q.push(1);
    
    vector<ll> cnt(n + 1);
    ll ans = 1;
    
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        cnt[dist[v]]++;
        
        for (int c: edges[v]) {
            if (dist[c] >= 1e8) {
                dist[c] = dist[v] + 1;
                q.push(c);
            }
        }
    }
    
    for (int i = 0; i <= n; i++) {
        if (cnt[i] == 0) break;
        
        ans = (ans * (cnt[i] + 1)) % mod;
    }
    cout << (ans + mod - 1) % mod;
    
    return 0;
}
