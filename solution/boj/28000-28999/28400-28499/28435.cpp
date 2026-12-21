// BOJ 28435 - 배수 피하기
// 난이도: Gold II
// 푼 날짜: 2023-08-06
// https://www.acmicpc.net/problem/28435

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

ll pow2(ll x) {
    ll fr = 2;
    ll ans = 1;
    
    while (x) {
        if (x % 2) ans = (ans * fr) % mod;
        
        fr = (fr * fr) % mod;
        x /= 2;
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll n, k;
    cin >> n >> k;
    
    vector<ll> group(k);
    
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        
        group[x % k]++;
    }
    
    ll total = 1;
    for (ll i = 0; i <= k / 2; i++) {
        if (i == 0 || (k % 2 == 0 && i == k / 2)) {
            total = (total * (group[i] + 1)) % mod;
        }
        else {
            ll p1 = pow2(group[i]);
            ll p2 = pow2(group[k - i]);
            total = (total * (p1 + p2 - 1)) % mod;
        }
    }
    
    total += (mod - n - 1);
    total %= mod;
    cout << total;

    return 0;
}
