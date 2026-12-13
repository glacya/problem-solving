// BOJ 12888 - 포화 이진 트리 도로 네트워크
// 난이도: Gold IV
// 푼 날짜: 2023-09-13
// https://www.acmicpc.net/problem/12888

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int h;
    cin >> h;
    
    vector<ll> dp(h + 1);
    dp[0] = 1;
    
    for (int i = 1; i <= h; i++) {
        ll v = 1;
        for (int j = 0; j <= i - 2; j++) {
            v += 2 * dp[j];
        }
        dp[i] = v;
    }
    
    cout << dp[h];
}
