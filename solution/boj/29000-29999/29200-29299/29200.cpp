// BOJ 29200 - 문제 수 줄이기
// 난이도: Platinum V
// 푼 날짜: 2023-08-21
// https://www.acmicpc.net/problem/29200

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

ll gcd(ll x, ll y) {
    ll a = max(x, y);
    ll b = min(x, y);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    cin >> N;
    
    vector<ll> levels(N);
    vector<ll> xor_sum(N + 1);
    
    ll xor_base = 0;
    for (int i = 0; i < N; i++) {
        cin >> levels[i];
        xor_sum[i + 1] = xor_sum[i] ^ levels[i];
        // cout << "Prefix = " << xor_sum[i + 1] << "\n";
    }
    
    vector<vector<ll>> dp(N + 1, vector<ll>(5));
    vector<vector<int>> fs(N + 1, vector<int>(2));
    
    fs[0] = {0, 0};
    
    for (int i = 1; i <= N; i++) {
        ll local_first = 0;
        int local_fdex = -1;
        ll local_second = 0;
        int local_sdex = -1;
        
        for (int j = 1; j <= i && j <= 4; j++) {
            dp[i][j] = -1;
            if (fs[i - j][0] == fs[i - j][1] || j != fs[i - j][0]) {
                if (dp[i - j][fs[i - j][0]] >= 0)
                dp[i][j] = dp[i - j][fs[i - j][0]] + (xor_sum[i] ^ xor_sum[i - j]);
            }
            else if (fs[i - j][1] >= 0) {
                if (dp[i - j][fs[i - j][1]] >= 0)
                dp[i][j] = dp[i - j][fs[i - j][1]] + (xor_sum[i] ^ xor_sum[i - j]);
            }
            
            if (dp[i][j] >= local_first) {
                local_sdex = local_fdex;
                local_second = local_first;
                
                local_first = dp[i][j];
                local_fdex = j;
            }
            else if (dp[i][j] >= local_second) {
                local_second = dp[i][j];
                local_sdex = j;
            }
        }
        
        fs[i] = {local_fdex, local_sdex};
    }
    
    // for (int i = 1; i <= N; i++) {
    //     for (int j = 1; j <= N; j++) {
    //         cout << dp[i][j] << " ";
    //     }
    //     cout << "\t";
    //     for (int j = 0; j < 2; j++) {
    //         cout << fs[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    
    cout << dp[N][fs[N][0]];
    
    return 0;
}
