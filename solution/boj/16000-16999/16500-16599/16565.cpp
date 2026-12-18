// BOJ 16565 - N포커
// 난이도: Gold II
// 푼 날짜: 2023-06-15
// https://www.acmicpc.net/problem/16565

#include <iostream>

using namespace std;

typedef long long ll;

constexpr ll mod = 10007;

ll pow(ll base, ll x) {
    ll ans = 1;
    ll fr = base;
    
    ll y = x;
    while (y) {
        if (y % 2) ans = (ans * fr) % mod;
        fr = (fr * fr) % mod;
        y /= 2;
    }
    return ans;
}

ll factorial(ll n) {
    if (n > 0) return (n * factorial(n - 1)) % mod;
    else return 1;
}

ll comb(ll n, ll r) {
    if (r > n) return 0;
    
    ll ans = factorial(n);
    ll denom = (pow(factorial(n - r), mod - 2) * pow(factorial(r), mod - 2)) % mod;
    return (ans * denom) % mod;
}

int main() {
    ll n;
    cin >> n;
    
    if (n < 4) {
        cout << 0;
        return 0;
    }
    
    if (n > 39) {
        cout << comb(52, n);
        return 0;
    }
    
    ll cases = 0;
    
    for (int i = 1; i <= n / 4; i++) {
        ll cn_select = comb(13, i);
        ll cn_cases = 0;
        ll pick_left = n - i * 4;
        
        cn_cases = comb(52 - i * 4, pick_left);
        
        if (i % 2) {
            cases = (cases + cn_select * cn_cases) % mod;
        }
        else {
            cases = (cases + cn_select * (mod - cn_cases)) % mod;
        }
    }
    
    cout << cases;

    return 0;
}
