// BOJ 17268 - 미팅의 저주
// 난이도: Gold III
// 푼 날짜: 2023-12-22
// https://www.acmicpc.net/problem/17268

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

ll mod = 987654321;

vector<ll> dp(5001, -1);

ll rec(int n) {
    if (dp[n] >= 0) return dp[n];
    
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ans += rec(i) * rec(n - 1 - i);
        ans %= mod;
    }
    
    return dp[n] = ans;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    n /= 2;
    
    dp[0] = 1;
    dp[1] = 1;
    
    cout << rec(n);
}
