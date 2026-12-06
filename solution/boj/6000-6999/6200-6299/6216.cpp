// BOJ 6216 - Protecting the Flowers
// 난이도: Gold II
// 푼 날짜: 2023-10-20
// https://www.acmicpc.net/problem/6216

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<pair<ll, ll>> cow(n);
    ll eat_total = 0;
    
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        
        eat_total += y;    
        cow[i] = {x, y};
    }
    
    auto cmp = [](const pair<ll, ll> &p1, const pair<ll, ll> &p2) -> bool {
        return p1.first * p2.second < p2.first * p1.second;
    };
    
    sort(cow.begin(), cow.end(), cmp);
    
    ll flowers = 0;
    for (int i = 0; i < n; i++) {
        eat_total -= cow[i].second;
        
        flowers += eat_total * cow[i].first * 2;
    }
    cout << flowers;
}
