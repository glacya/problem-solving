// BOJ 29199 - 활쏘기 대결
// 난이도: Gold I
// 푼 날짜: 2023-08-21
// https://www.acmicpc.net/problem/29199

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;
    
    vector<ll> targets(N);
    
    for (int i = 0; i < N; i++) {
        ll x;
        cin >> x;
        
        if (i > 0) {
            targets[i] = targets[i - 1] + x;
        }
        else targets[i] = x;
    }
    
    vector<ll> dp(N);
    dp[0] = max(0ll, targets[0]);
    
    for (int i = 1; i < N; i++) {
        dp[i] = max(dp[i - 1], targets[i] - dp[i - 1]);
    }
    cout << dp[N - 1];

    return 0;
}
