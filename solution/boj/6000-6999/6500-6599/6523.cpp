// BOJ 6523 - 요세푸스 한 번 더!
// 난이도: Gold II
// 푼 날짜: 2024-01-14
// https://www.acmicpc.net/problem/6523

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        ll n;
        cin >> n;
        
        if (n == 0) break;
        
        ll a, b;
        cin >> a >> b;
        
        ll v = 0;
        ll cnt = 1;
        unordered_map<ll, ll> s;
        s[0] = 0;
        while (1) {
            ll next = (v * v) % n;
            next = (a * next) % n;
            next = (next + b) % n;
            
            if (s.find(next) == s.end()) {
                s[next] = cnt++;
                v = next;
            }
            else {
                cout << n - cnt + s[next] << "\n";
                break;
            }
        }
    }
}
