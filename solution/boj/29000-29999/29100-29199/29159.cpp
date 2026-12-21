// BOJ 29159 - 케이크 두 개
// 난이도: Silver III
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/29159

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1000000007;

class Fraction {
    ll a;
    ll b;
    
    Fraction(ll a, ll b) {
        this->a = a;
        this->b = b;
    }
};

ll gcd(ll a, ll b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    ll x1 = 0;
    ll y1 = 0;
    ll x2 = 0;
    ll y2 = 0;
    
    for (int i = 0; i < 4; i++) {
        ll x, y;
        cin >> x >> y;
        
        x1 += x;
        y1 += y;
    }
    
    for (int i = 0; i < 4; i++) {
        ll x, y;
        cin >> x >> y;
        
        x2 += x;
        y2 += y;
    }
    
    ll sx = x2 - x1;
    ll sy = y2 - y1;
    
    if (sx < 0) {
        sx = -sx;
        sy = -sy;
    }
    
    ll g = gcd(abs(sy), sx);
    sy /= g;
    sx /= g;
    
    if (sx == 1) {
        cout << sy << " ";
    }
    else {
        cout << sy << "/" << sx << " ";
    }
    
    ll nume = y1 * (x2 - x1) - x1 * (y2 - y1);
    ll denom = 4 * (x2 - x1);
    
    if (denom < 0) {
        denom = -denom;
        nume = -nume;
    }
    
    g = gcd(abs(nume), denom);
    nume /= g;
    denom /= g;
    
    if (denom == 1) {
        cout << nume << " ";
    }
    else {
        cout << nume << "/" << denom << " ";
    }
}
