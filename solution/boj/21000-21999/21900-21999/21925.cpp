// BOJ 21925 - 짝수 팰린드롬
// 난이도: Gold III
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/21925

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    vector<vector<int>> palin(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    for (int i = 1; i < n; i++) {
        for (int j = i - 1; j >= 0; j--) {
            if (arr[j] == arr[2 * i - j - 1]) {
                palin[j].push_back(2 * i - j - 1);
            }
            else break;
        }
    }
    
    vector<int> dp(n + 1, -1);
    dp[0] = 0;
    
    for (int i = 0; i < n; i += 2) {
        if (dp[i] < 0) continue;
        for (int p: palin[i]) {
            dp[p + 1] = dp[i] + 1;
        }
    }
    
    cout << dp[n];
}
