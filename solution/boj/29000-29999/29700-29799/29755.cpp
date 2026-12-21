// BOJ 29755 - 블랙홀과 소행성
// 난이도: Silver I
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29755

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<ll> blackhole(n);
    vector<ll> planet(m);
    vector<ll> mass(m);
    
    for (int i = 0; i < n; i++) {
        cin >> blackhole[i];
    }
    
    for (int i = 0; i < m; i++) {
        cin >> planet[i] >> mass[i];
    }
    
    sort(blackhole.begin(), blackhole.end());
    
    ll max_power = 1;
    
    for (int i = 0; i < m; i++) {
        auto it1 = lower_bound(blackhole.begin(), blackhole.end(), planet[i]);
        if (it1 != blackhole.begin()) it1--;
        
        auto it2 = lower_bound(blackhole.begin(), blackhole.end(), planet[i]);
        
        ll p = abs(planet[i] - (*it1)) * mass[i];
        if (it2 != blackhole.end()) {
            p = min(abs(planet[i] - (*it2)) * mass[i], p);
        }
        
        max_power = max(max_power, p);
    }
    cout << max_power;
}
