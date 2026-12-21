// BOJ 20975 - Just Stalling
// 난이도: Silver I
// 푼 날짜: 2023-05-06
// https://www.acmicpc.net/problem/20975

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <functional>

using namespace std;
typedef long long ll;

map<ll, ll, std::greater<ll>> cows;
map<ll, ll, std::greater<ll>> stalls;

ll factorial(ll n) {
    if (n <= 0) return 1;
    else return n * factorial(n - 1);
}

ll comb(ll n, ll r) {
    if (n == r) return 1;
    else if (n < r) return 0;
    
    return factorial(n) / factorial(r) / factorial(n - r);
}

int main()
{
    int N;
    cin >> N;
    
    for (int i = 0; i < N; i++) {
        ll c;
        cin >> c;
        
        if (cows.find(c) == cows.end()) {
            cows[c] = 1;
        }
        else {
            cows[c]++;
        }
    }
    for (int i = 0; i < N; i++) {
        ll sta;
        cin >> sta;
        
        if (stalls.find(sta) == stalls.end()) {
            stalls[sta] = 1;
        }
        else {
            stalls[sta]++;
        }
    }
    
    ll cases = 1;
    ll cows_assigned = 0;
    for (auto c: cows) {
        ll stall_ok = 0;
        for (auto s: stalls) {
            if (s.first < c.first) break;
            
            stall_ok += s.second;
        }
        cases *= comb(stall_ok - cows_assigned, c.second);
        
        cows_assigned += c.second;
    }
    
    cout << cases;

    return 0;
}
