// BOJ 11616 - Digit Division
// 난이도: Gold III
// 푼 날짜: 2023-10-01
// https://www.acmicpc.net/problem/11616

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    ll n, m;
    cin >> n >> m;
    
    string s;
    cin >> s;
    
    ll mod = 1e9 + 7;
    ll partitions = 0;
    ll current_division = 0;
    for (int i = 0; i < n; i++) {
        ll x = s[i] - '0';
        ll value = x % m;
        
        current_division = (current_division * 10 + value) % m;
        
        if (current_division == 0) {
            partitions++;
        }
    }
    
    if (current_division) {
        cout << 0;
    }
    else {
        ll k = partitions - 1;
        ll f = 2;
        ll result = 1;
        while (k) {
            if (k % 2) result = (result * f) % mod;
            f = (f * f) % mod;
            k /= 2;
        }
        cout << result;
    }
}
