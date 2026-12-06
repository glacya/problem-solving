// BOJ 1843 - 방정식
// 난이도: Gold III
// 푼 날짜: 2026-12-02
// https://www.acmicpc.net/problem/1843

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

void backtrack(ll current, int index, const vector<pair<ll, ll>> &exponents, vector<ll> &divisors) {
    if (index == (int) exponents.size()) {
        divisors.push_back(current);
        return;
    }

    ll value = 1;
    for (ll i = 0; i <= exponents[index].second; i++) {
        backtrack(current * value, index + 1, exponents, divisors);
        value *= exponents[index].first;
    }

    return;
}

int main() {    
    vector<ll> primes;
    vector<bool> not_prime(500001, false);

    for (ll i = 2; i <= 500000; i++) {
        if (!not_prime[i]) {
            for (ll j = i; i * j <= 500000; j++) {
                not_prime[i * j] = true;
            }
            primes.push_back(i);
        }
    }
    
    ll n;
    cin >> n;

    // Case 1.
    ll k = (n - 1) / 2;
    ll ans1 = (n - k - 1) * k; 

    cout << ans1 << "\n";


    // Case 2.
    vector<pair<ll, ll>> exponents;
    vector<ll> divisors;

    ll value = n;

    for (int prime: primes) {
        if (prime * prime > value) break;

        ll e = 0;
        while (value % prime == 0) {
            value /= prime;
            e++;
        }

        if (e > 0) exponents.push_back(make_pair(prime, e));
    }

    if (value > 1) {
        exponents.push_back(make_pair(value, 1));
    }

    backtrack(1, 0, exponents, divisors);

    sort(divisors.begin(), divisors.end());

    ll ans2 = 0;

    for (int i = 0; i < (int) divisors.size(); i++) {
        for (int j = i; j < (int) divisors.size(); j++) {
            if (find(divisors.begin(), divisors.end(), divisors[i] + divisors[j]) != divisors.end()) {
                ans2++;
            }
        }
    }

    cout << ans2 << "\n";

    // Case 3
    ll ans3 = 0;

    for (int i = 2; i < (int) primes.size(); i++) {
        if (primes[i] > n) break;

        if (primes[i] == primes[i - 1] + 2) {
            ans3++;
        }
    }
    
    cout << ans3 << "\n";

    return 0;
}
