// BOJ 29792 - 규칙적인 보스돌이
// 난이도: Gold V
// 푼 날짜: 2023-09-08
// https://www.acmicpc.net/problem/29792

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

ll roundup(ll x, ll y) {
    return (x + (y - x % y) % y) / y;
}

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<ll> dps(n);
    vector<ll> bhp(k);
    vector<ll> meso(k);
    
    for (int i = 0; i < n; i++) {
        cin >> dps[i];
    }
    
    for (int i = 0; i < k; i++) {
        cin >> bhp[i] >> meso[i];
    }
    
    // sort(dps.begin(), dps.end(), greater<ll>());
    vector<ll> meso_work(n);
    ll meso_total = 0;
    for (int z = 0; z < n; z++) {
        vector<vector<ll>> dp(k + 1, vector<ll>(901, 0));
        
        for (int i = 1; i <= k; i++) {
            ll boss_time = roundup(bhp[i - 1], dps[z]);
            // cout << "Boss " << i << " took: " << boss_time << "\n";
            for (ll j = 1; j <= 900; j++) {
                dp[i][j] = dp[i - 1][j];
                
                if (j >= boss_time) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j - boss_time] + meso[i - 1]);
                }
            }
        }
        
        // cout << "Character " << z << ": " << dp[k][900] << "\n";
        // meso_total += dp[k][900];
        meso_work[z] = dp[k][900];
    }
    
    sort(meso_work.begin(), meso_work.end(), greater<ll>());
    
    for (int i = 0; i < m; i++) {
        meso_total += meso_work[i];
    }
    
    cout << meso_total;
    
    return 0;
}
