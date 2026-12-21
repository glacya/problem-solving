// BOJ 28467 - Spell Cards
// 난이도: Gold III
// 푼 날짜: 2023-08-24
// https://www.acmicpc.net/problem/28467

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    vector<ll> cards(n);
    vector<vector<pair<ll, ll>>> dp(n + 1, vector<pair<ll, ll>>(n));
    
    for (int i = 0; i < n; i++) {
        cin >> cards[i];
        
        dp[1][i] = make_pair(0, cards[i]);
    }
    
    for (int i = 2; i <= n; i++) {
        for (int j = 0; j <= n - i; j++) {
            ll mana_sum = 1e18;
            ll card_mana = -1;
            // cout << "On dp(" << i << ", " << j << ")\n";
            
            for (int x = 1; x < i; x++) {
                // cout << "  calculate dp(" << x << ", " << j << ") and dp(" << i - x << ", " << j + x << ")\n";
                ll this_mana = dp[x][j].first + dp[i - x][j + x].first + dp[x][j].second + dp[i - x][j + x].second;
                ll this_card = max(dp[x][j].second, dp[i - x][j + x].second);
                
                if (this_mana < mana_sum) {
                    mana_sum = this_mana;
                    card_mana = this_card;
                }
                else if (mana_sum == this_mana && this_card < card_mana) {
                    mana_sum = this_mana;
                    card_mana = this_card;
                }
            }
            
            dp[i][j] = make_pair(mana_sum, card_mana);
            // cout << "dp(" << i << ", " << j << ") = (" << mana_sum << ", " << card_mana << ")\n";
        }
    }
    cout << dp[n][0].first;

    return 0;
}
