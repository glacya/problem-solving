// BOJ 29261 - 소수 세기
// 난이도: Platinum IV
// 푼 날짜: 2023-08-27
// https://www.acmicpc.net/problem/29261

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main()
{
    int p;
    cin >> p;
    
    vector<int> primes;
    vector<bool> not_prime(p + 1);
    
    if (p <= 3) {
        cout << 1;
        return 0;
    }
    
    for (int i = 2; i <= p; i++) {
        if (!not_prime[i]) {
            primes.push_back(i);
            for (int j = 2; i * j <= p; j++) {
                not_prime[i * j] = true;
            }
        }
    }
    
    vector<ll> dp(p + 1);
    dp[2] = 1;
    dp[3] = 1;
    
    for (int i = 2; i < primes.size(); i++) {
        auto it = lower_bound(primes.begin(), primes.end(), (primes[i] - 1) / 2);
        
        while (it != primes.end()) {
            ll p1 = (*it);
            ll p2 = primes[i] - p1 - 1;
            
            if (!not_prime[p2]) {
                dp[primes[i]] = dp[p1] + dp[p2] + 1;
                break;
            }
            
            it++;
        }
    }
    
    cout << dp[p];
    
    // O(n^2) code

    return 0;
}
