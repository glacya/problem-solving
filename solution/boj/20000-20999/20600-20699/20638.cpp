// BOJ 20638 - Universal and Existential Quantifiers
// 난이도: Gold II
// 푼 날짜: 2024-01-02
// https://www.acmicpc.net/problem/20638

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    ll l;
    cin >> n >> l;
    
    vector<pair<ll, ll>> itvs(n);
    map<ll, int> imos;
    
    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        
        itvs[i] = {a, b};
        imos[a]++;
        imos[b]--;
    }
    
    auto cmpr = [](const pair<ll, ll> &p1, const pair<ll, ll> &p2) -> bool {
        if (p1.first == p2.first) return p1.second > p2.second;
        return p1.first < p2.first;
    };
    
    sort(itvs.begin(), itvs.end(), cmpr);
    
    ll right = 0;
    int idx = 0;
    
    int x = 0;
    
    while (right < l) {
        x++;
        
        ll b = right;
        
        while (idx < n && itvs[idx].first <= b) {
            if (itvs[idx].second > b) {
                right = max(itvs[idx].second, right);
            }
            idx++;
        }
    }
    
    int minv = 1e9;
    int val = 0;
    for (auto p: imos) {
        val += p.second;
        
        if (val > 0)
            minv = min(minv, val);
    }
    
    int y = n - minv + 1;
    
    cout << x << " " << y;
}
