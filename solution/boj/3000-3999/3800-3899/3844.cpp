// BOJ 3844 - 백준 공화국
// 난이도: Gold I
// 푼 날짜: 2023-06-08
// https://www.acmicpc.net/problem/3844

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;
vector<ll> primes;

ll pow(ll x, ll r) {
    ll ans = 1;
    ll fr = x;
    while (r) {
        if (r % 2) ans = (ans * fr) % mod;
        
        fr = (fr * fr) % mod;
        r /= 2;
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    vector<bool> is_prime(1e7 + 1, true);
    for (ll i = 2; i < 3163; i++) {
        if (is_prime[i]) {
            for (ll j = 2; i * j < 1e7 + 1; j++) {
                is_prime[i * j] = false;
            }
            primes.push_back(i);
        }
    }
    
    for (ll i = 3163; i < 1e7 + 1; i++) {
        if (is_prime[i]) primes.push_back(i);
    }
    
    while (1) {
        ll n;
        cin >> n;
        if (n == 0) break;
        
        ll ps = primes.size();
        
        ll d = 1;
        for (int i = 0; i < ps; i++) {
            ll p = primes[i];
            ll count = 0;
            ll number = n;
            while (number) {
                count += number / p;
                number /= p;
            }
            // cout << p << " " << count << "\n";
            if (count % 2) count--;
            if (count > 0) {
                d = (d * pow(p, count)) % mod;
            }
            
        }
        cout << d << "\n";
    }

    return 0;
}
