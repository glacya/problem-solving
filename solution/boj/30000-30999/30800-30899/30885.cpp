// BOJ 30885 - Φ²
// 난이도: Gold IV
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30885

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll gcd(ll a, ll b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    list<pair<ll, int>> lives;
    
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        
        lives.push_back({x, i + 1});
    }
    
    auto it = lives.begin();
    while (lives.size() > 1) {
        // cout << "On iterator: " << it->first << ", " << it->second << "\n"; 
        
        ll collect = 0;
        
        if (it != lives.begin()) {
            auto it_prev = it;
            it_prev--;
            
            if (it_prev->first <= it->first) {
                collect += it_prev->first;
                lives.erase(it_prev);
            }
        }
        
        auto it_next = it;
        it_next++;
        
        if (it_next != lives.end()) {    
            if (it_next->first <= it->first) {
                collect += it_next->first;
                lives.erase(it_next);
            }
        }
        
        it->first += collect;
        // cout << "..became " << it->first << ", " << it->second << "\n";
        
        it++;
        
        if (it == lives.end()) {
            it = lives.begin();
        }
    }
    
    cout << lives.begin()->first << " " << lives.begin()->second << "\n";
}
