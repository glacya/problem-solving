// BOJ 17841 - UNIST는 무엇의 약자일까?
// 난이도: Gold III
// 푼 날짜: 2025-07-13
// https://www.acmicpc.net/problem/17841

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using ll = long long;
using namespace std;

ll mod = 1000000007;

int main() {
    fastio;

    int n;
    cin >> n;

    const string unist = "UNIST";

    vector<ll> dp(6);

    dp[0] = 1;

    for (int i = 0; i < n; i++) {
        string str;
        cin >> str;

        // cout << "String " << str << "\t";

        vector<ll> ndp(6);

        for (int base = 0; base <= 5; base++) {
            for (int sublen = 0; base + sublen <= 5; sublen++) {
                if (str.substr(0, sublen) == unist.substr(base, sublen)) {
                    ndp[base + sublen] = (ndp[base + sublen] + dp[base]) % mod;
                }
                else {
                    break;
                }
            }
        }

        // cout << "Index " << i << "\n";
        // for (int k = 0; k <= 5; k++) {
        //     cout << ndp[k] << " ";
        // }
        // cout << "\n";

        dp = ndp;
    }

    cout << dp[5] << "\n";
}
