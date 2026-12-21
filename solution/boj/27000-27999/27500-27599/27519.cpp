// BOJ 27519 - 소수의 합
// 난이도: Gold II
// 푼 날짜: 2023-07-06
// https://www.acmicpc.net/problem/27519

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll mod = 1e9 + 7;
    vector<ll> primes;
    vector<bool> is_prime(100001, true);
    
    for (int i = 2; i < 318; i++) {
        if (is_prime[i]) {
            for (int j = 2; i * j <= 100000; j++) {
                is_prime[i * j] = false;
            }
        }
    }
    
    for (int i = 2; i <= 100000; i++) {
        if (is_prime[i]) primes.push_back((ll) i);
    }
    
    int t;
    cin >> t;
    
    vector<ll> dp(100001);
    
    dp[0] = 1;
    
    for (int i: primes) {
        for (int j = 1; j <= 100000; j++) {
            if (j - i >= 0) {
                dp[j] += dp[j - i];
                dp[j] %= mod;
            }
        }
    }
    
    for (int z = 0; z < t; z++) {
        int n;
        cin >> n;
        
        cout << dp[n] << "\n";
    }

    return 0;
}
