// BOJ 13439 - 팩토리얼과 점화식
// 난이도: Platinum V
// 푼 날짜: 2023-06-12
// https://www.acmicpc.net/problem/13439

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll mod = 1e9 + 9;
    ll n, k;
    cin >> n >> k;
    vector<vector<ll>> dp(n + 1, vector<ll>(k + 1));
    
    for (ll i = n; i > 0; i--) {
        for (ll j = k; j > 0; j--) {
            if (i == n) dp[i][j] = 1;
            else if (j == k) {
                dp[i][j] = 1;
            }
            else {
                dp[i][j] = dp[i + 1][j] + dp[i][j + 1];
                dp[i][j] %= mod;
            }
        }
    }
    // cout << dp[1][1] << "\n";
    
    unordered_map<ll, ll> factors;
    
    for (ll i = n; i > 0; i--) {
        ll value = i;
        
        for (ll j = 2; j * j <= i; j++) {
            ll jc = 0;
            while (value % j == 0) {
                jc++;
                value /= j;
            }
            
            if (factors.find(j) == factors.end()) {
                factors[j] = 0;
            }
            factors[j] += dp[i][1] * jc;
            factors[j] %= mod;
        }
        
        if (value > 1) {
            if (factors.find(value) == factors.end()) {
                factors[value] = 0;
            }
            factors[value] += dp[i][1];
            factors[value] %= mod;
        }
    }
    
    ll ans = 1;
    for (auto f: factors) {
        ans = (ans * ((f.second + 1) % mod)) % mod;
    }
    cout << ans;

    return 0;
}
