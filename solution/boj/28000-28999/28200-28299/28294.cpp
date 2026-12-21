// BOJ 28294 - 프랙탈
// 난이도: Gold III
// 푼 날짜: 2023-08-03
// https://www.acmicpc.net/problem/28294

#include <iostream>

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

ll pow(ll x, ll n) {
    ll fr = x;
    ll ans = 1;
    
    while (n) {
        if (n % 2) ans = (ans * fr) % mod;
        fr = (fr * fr) % mod;
        n /= 2;
    }
    
    return ans;
}

ll reci(ll x) {
    return pow(x, mod - 2ll);
}

int main()
{
    ll n, a;
    cin >> n >> a;
    
    ll base_term = pow(n, a + 1ll);
    ll total = base_term;
    
    ll seq_base = (pow(n, a) * (n - 2)) % mod;
    ll ratio_multiple = (pow(n - 1ll, a) * reci(pow(n, a))) % mod;
    ll ratio_sum = (seq_base * n) % mod;
    ratio_sum = (ratio_sum * (1ll + mod - ratio_multiple)) % mod;
    total += ratio_sum;
    total %= mod;
    
    cout << total;

    return 0;
}
