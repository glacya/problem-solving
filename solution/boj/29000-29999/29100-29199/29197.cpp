// BOJ 29197 - 아침 태권도
// 난이도: Silver I
// 푼 날짜: 2023-08-18
// https://www.acmicpc.net/problem/29197

#include <iostream>
#include <map>
#include <algorithm>

using namespace std;
typedef long long ll;

constexpr ll m = 10001;
map<ll, int> v1;
map<ll, int> v2;

ll gcd(ll x, ll y) {
    ll a = max(x, y);
    ll b = min(x, y);
    
    // cout << "gcd(" << a << ", " << b << ")\n";
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}


int df(ll a, ll b) {
    ll x = a;
    ll y = b;
    
    // cout << "start\n";
    
    int xsign = 0;
    if (x < 0) {
        xsign = 1;
        y = -y;
        x = -x;
    }
    
    ll key = 0;
    if (y < 0) {
        key = m * m;
        y = -y;
    }
    
    if (x == 0) y = 1;
    if (y == 0) x = 1;
    
    ll g = gcd(x, y);
    x /= g;
    y /= g;
    
    key += y * m;
    key += x;
    
    // cout << x << " " << y << " " << key << "\n";
    
    if (xsign == 0) {
        if (v1.find(key) != v1.end()) {
            return 0;
        }
        else {
            v1[key] = 1;
            return 1;
        }
    }
    else {
        if (v2.find(key) != v2.end()) {
            return 0;
        }
        else {
            v2[key] = 1;
            return 1;
        }
    }
}

int main()
{
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    // cout.tie(0);
    
    int n;
    cin >> n;
    
    int student = 0;
    
    for (int i = 0; i < n; i++) {
        ll x, y;
        cin >> x >> y;
        student += df(x, y);
    }
    
    cout << student;

    return 0;
}
