// BOJ 11402 - 이항 계수 4
// 난이도: Platinum IV
// 푼 날짜: 2023-04-19
// https://www.acmicpc.net/problem/11402

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

ll modulo_inverse(ll base, ll power_arg, ll p) {
    ll reciprocal = 1;
    ll power = power_arg;
    ll frame = base;
    while (power > 0) {
        if (power % 2) {
            reciprocal = (reciprocal * frame) % p;
        }
        frame = (frame * frame) % p;
        power /= 2;
    }
    return reciprocal;
}

int main() {
    ll n, k, m;
    cin >> n >> k >> m;
    vector<ll> factorial(m + 1);
    vector<ll> ns;
    vector<ll> ks;
    
    factorial[0] = 1;
    for (int i = 1; i <= m; i++) {
        factorial[i] = (factorial[i - 1] * i) % m;
    }
    
    while (1) {
        ns.push_back(n % m);
        ks.push_back(k % m);
        n /= m;
        k /= m;
        if (n == 0 || k == 0) break;
    }
    
    ll answer = 1;
    for (int i = 0; i < (int) ns.size(); i++) {
        ll ni = ns[i];
        ll ki = ks[i];
        
        if (ni < ki) {
            answer = 0;
            break;
        }
        
        answer = (answer * (factorial[ni] * modulo_inverse((factorial[ni - ki] * factorial[ki]) % m, m - 2 , m)) % m) % m;
    }
    cout << answer;

    return 0;
}
