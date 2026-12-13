// BOJ 13977 - 이항 계수와 쿼리
// 난이도: Platinum V
// 푼 날짜: 2023-04-19
// https://www.acmicpc.net/problem/13977

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;
constexpr ll p = 1e9 + 7;

ll modulo_inverse(ll base, ll power_arg) {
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
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll m;
    vector<ll> factorial(4000001);
    cin >> m;
    
    factorial[0] = 1;
    for (int i = 1; i <= 4000000; i++) {
        factorial[i] = (factorial[i - 1] * i) % p;
    }
    
    for (int i = 0; i < m; i++) {
        ll n, k;
        cin >> n >> k;
        cout << (factorial[n] * (modulo_inverse((factorial[k] * factorial[n - k]) % p, p - 2))) % p << "\n";
    }

    return 0;
}
