// BOJ 22358 - 스키장
// 난이도: Gold II
// 푼 날짜: 2023-05-20
// https://www.acmicpc.net/problem/22358

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;
typedef long long ll;

unordered_map<ll, vector<pair<ll, ll>>> ski;
unordered_map<ll, vector<ll>> lift;
vector<vector<ll>> dist;

ll dp(ll vertex, ll rev, ll k, ll t) {
    if (rev == k && vertex == t) return 0;
    if (dist[vertex][rev] != -1) return dist[vertex][rev];
    
    ll value = -1e17;
    if (ski.find(vertex) != ski.end()) {
        for (pair<ll, ll> p: ski[vertex]) {
            value = max(value, dp(p.first, rev, k, t) + p.second);
        }
    }
    
    if (rev < k && lift.find(vertex) != lift.end()) {
        for (ll p: lift[vertex]) {
            value = max(value, dp(p, rev + 1, k, t));
        }
    }
    
    // cout << "dp(" << vertex << ", " << rev << ") returned " << value << endl;
    
    return dist[vertex][rev] = value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m, k, s, t;
    cin >> n >> m >> k >> s >> t;
    dist = vector<vector<ll>>(n + 1, vector<ll>(k + 1, -1));
    
    for (ll i = 0; i < m; i++) {
        ll a, b, t;
        cin >> a >> b >> t;
        
        if (ski.find(a) != ski.end()) {
            ski[a].push_back(make_pair(b, t));
        }
        else {
            ski[a] = vector<pair<ll, ll>>(1, make_pair(b, t));
        }
        
        if (lift.find(b) != lift.end()) {
            lift[b].push_back(a);
        }
        else {
            lift[b] = vector<ll>(1, a);
        }
    }
    
    ll ans = dp(s, 0, k, t);
    
    cout << (ans < 0 ? -1 : ans);

    return 0;
}
