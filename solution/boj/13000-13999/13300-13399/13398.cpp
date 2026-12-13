// BOJ 13398 - 연속합 2
// 난이도: Gold IV
// 푼 날짜: 2023-12-13
// https://www.acmicpc.net/problem/13398

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    ll d1 = 0;
    ll d2 = 0;
    ll mv = -1e18;
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        
        ll nd1 = max(d1 + x, x);
        ll nd2 = max(d2 + x, d1);
        
        d1 = nd1;
        d2 = nd2;
        
        mv = max(mv, d1);
        if (i > 1) {
            mv = max(mv, d2);
        }
    }
    cout << mv;
    // for (int i = 1; i <= n; i++) {
    //     cout << dp[i][0] << ", " << dp[i][1] << "\n";
    // }
}
