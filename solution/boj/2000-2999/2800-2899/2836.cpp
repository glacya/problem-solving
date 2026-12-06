// BOJ 2836 - 수상 택시
// 난이도: Gold III
// 푼 날짜: 2023-09-27
// https://www.acmicpc.net/problem/2836

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    ll n, m;
    cin >> n >> m;
    
    vector<pair<ll, ll>> load(n);
    int rev = 0;
    
    for (int i = 0; i < n; i++) {
        int s, d;
        cin >> s >> d;
        
        if (s > d) {
            load[rev++] = make_pair(d, s);
        }
    }
    
    load.resize(rev);
    sort(load.begin(), load.end());
    
    vector<pair<ll, ll>> combined;
    
    int index = 0;
    while (index < rev) {
        pair<ll, ll> intv = load[index];
        
        while (index < rev && load[index].first <= intv.second) {
            intv.second = max(intv.second, load[index].second);
            
            index++;
        }
        combined.push_back(intv);
    }
    
    ll dist = m;
    for (auto p: combined) {
        dist += (p.second - p.first) * 2;
    }
    cout << dist;
}
