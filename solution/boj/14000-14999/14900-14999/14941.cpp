// BOJ 14941 - 호기심
// 난이도: Gold II
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/14941

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    vector<bool> not_prime(100000);
    vector<ll> primes;
    
    for (ll i = 2; i < 100000; i++) {
        if (!not_prime[i]) {
            primes.push_back(i);
            for (int j = 2; i * j < 100000; j++) {
                not_prime[i * j] = true;
            }
        }
    }
    int ps = primes.size();
    vector<ll> f_odd(ps);     // F starting from odd-indexed prime
    vector<ll> f_even(ps);    // F starting from even-indexed prime
    
    ll prev_odd = 0;
    ll prev_even = 0;
    for (int i = 0; i < ps; i++) {
        f_odd[i] = prev_odd;
        f_even[i] = prev_even;
        if (i % 2) {
            f_odd[i] += primes[i] * 3;
            f_even[i] -= primes[i];
        }
        else {
            f_odd[i] -= primes[i];
            f_even[i] += primes[i] * 3;
        }
        prev_odd = f_odd[i];
        prev_even = f_even[i];
    }
    
    // for (int i = 0; i < ps; i++) {
    //     cout << f_even[i] << " ";
    // }
    // cout << "\n";
    // for (int i = 0; i < ps; i++) {
    //     cout << f_odd[i] << " ";
    // }
    // cout << "\n";
    
    while (t--) {
        ll u, v;
        cin >> u >> v;
        
        auto it1 = lower_bound(primes.begin(), primes.end(), u);
        auto it2 = upper_bound(primes.begin(), primes.end(), v);
        
        if (it2 != primes.begin()) it2--;
        
        int d1 = distance(primes.begin(), it1);
        int d2 = distance(primes.begin(), it2);
        
        ll val = (d1 % 2) ? f_odd[d2] : f_even[d2];
        
        if (it1 != primes.begin()) {
            val -= (d1 % 2) ? f_odd[d1 - 1] : f_even[d1 - 1];
        }
        
        cout << val << "\n";
    }
}
