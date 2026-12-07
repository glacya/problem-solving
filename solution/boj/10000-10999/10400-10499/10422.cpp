// BOJ 10422 - 괄호
// 난이도: Gold IV
// 푼 날짜: 2023-12-08
// https://www.acmicpc.net/problem/10422

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    ll mod = 1e9 + 7;
    
    vector<ll> dp(2501);
    dp[0] = 1;
    
    for (int i = 1; i <= 2500; i++) {
        for (int j = 0; j < i; j++) {
            dp[i] += (dp[j] * dp[i - j - 1]) % mod;
            dp[i] %= mod;
        }
    }
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        if (n % 2) cout << "0\n";
        else cout << dp[n / 2] << "\n";
    }
}
