// BOJ 28422 - XOR 카드 게임
// 난이도: Silver I
// 푼 날짜: 2023-08-16
// https://www.acmicpc.net/problem/28422

#include <bits/stdc++.h>

using namespace std;
typedef int ll;

ll count_ones(ll x) {
    ll v = 0;
    ll t = x;
    
    while (t) {
        if (t % 2) v++;
        t /= 2;
    }
    
    return v;
}

int main()
{
    int n;
    cin >> n;
    
    vector<ll> card(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> card[i];
    }
    
    vector<ll> dp(n + 1, 0);
    
    for (int i = 2; i <= n; i++) {
        if (i != 3) {
            ll x = card[i] ^ card[i - 1];
            ll score = count_ones(x);
            dp[i] = dp[i - 2] + score;
            // cout << "dp[" << i << "] with i - 2: " << dp[i] << "\n";
        }
        
        if (i > 2 && i != 4) {
            ll x = card[i] ^ card[i - 1] ^ card[i - 2];
            ll ns = count_ones(x);
            dp[i] = max(dp[i], dp[i - 3] + ns);
            // cout << "dp[" << i << "] with i - 3: " << dp[i] << "\n";
        }
        // cout << "Final dp[" << i << "] = " << dp[i] << "\n";
    }
    
    cout << dp[n];

    return 0;
}
