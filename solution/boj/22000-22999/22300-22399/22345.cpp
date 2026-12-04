// BOJ 22345 - 누적 거리
// 난이도: Gold II
// 푼 날짜: 2023-10-30
// https://www.acmicpc.net/problem/22345

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, q;
    cin >> n >> q;
    
    vector<pair<ll, ll>> village(n);
    vector<ll> prefix_dist(n + 1);
    vector<ll> prefix_people(n + 1);
    
    for (int i = 0; i < n; i++) {
        ll a, x;
        cin >> a >> x;
        
        village[i] = {x, a};
    }
    
    sort(village.begin(), village.end());
    
    for (int i = 0; i < n; i++) {
        prefix_dist[i + 1] = prefix_dist[i] + village[i].first * village[i].second;
        prefix_people[i + 1] = prefix_people[i] + village[i].second;
    }
    
    while (q--) {
        ll v;
        cin >> v;
        
        pair<ll, ll> pl = make_pair(v, 1e9);
        auto it = lower_bound(village.begin(), village.end(), pl);
        int d = distance(village.begin(), it);
        
        ll left = v * prefix_people[d] - prefix_dist[d];
        ll right = prefix_dist[n] - prefix_dist[d] - v * (prefix_people[n] - prefix_people[d]);
        
        cout << left + right << "\n";
    }
}
