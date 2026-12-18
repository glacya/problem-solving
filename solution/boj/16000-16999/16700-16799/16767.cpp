// BOJ 16767 - Convention II
// 난이도: Gold II
// 푼 날짜: 2024-01-03
// https://www.acmicpc.net/problem/16767

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

class Cow {
public:
    ll arrive;
    ll eat;
    int order;
    
    Cow() {}
    Cow(ll a, ll e, int o): arrive(a), eat(e), order(o) {}
    
    bool operator<(const Cow &c) const {
        return this->order > c.order;
    }
};

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<Cow> cow(n);
    
    for (int i = 0; i < n; i++) {
        ll a, e;
        cin >> a >> e;
        
        cow[i] = Cow(a, e, i);
    }
    
    auto cmp = [](const Cow &c1, const Cow &c2) -> bool {
        if (c1.arrive == c2.arrive) return c1.order < c2.order;
        return c1.arrive < c2.arrive;
    };
    
    sort(cow.begin(), cow.end(), cmp);
    
    priority_queue<Cow> pq;
    int idx = 0;
    ll max_wait = 0;
    ll time_now = 0;
    while (idx < n || !pq.empty()) {
        if (pq.empty()) {
            pq.push(cow[idx++]);
        }
        
        auto c = pq.top();
        pq.pop();
        
        // cout << "Order " << c.order << ": arrived " << c.arrive << " and eating for " << c.eat << "\n";
        // cout << "current time is " << time_now << ", waited " << time_now - c.arrive << "\n";
        
        max_wait = max(max_wait, time_now - c.arrive);
        time_now = max(time_now, c.arrive) + c.eat;
        
        while (idx < n && cow[idx].arrive < time_now) {
            pq.push(cow[idx++]);
        }
    }
    
    cout << max_wait;
}
