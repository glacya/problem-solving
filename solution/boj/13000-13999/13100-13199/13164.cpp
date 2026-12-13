// BOJ 13164 - 행복 유치원
// 난이도: Gold V
// 푼 날짜: 2023-09-23
// https://www.acmicpc.net/problem/13164

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    ll cost = 0;
    vector<ll> height(n);
    
    for (int i = 0; i < n; i++) {
        cin >> height[i];
    }
    
    vector<ll> diff(n - 1);
    
    for (int i = 0; i < n - 1; i++) {
        diff[i] = height[i + 1] - height[i];
    }
    
    sort(diff.begin(), diff.end());
    
    for (int i = 0; i < n - k; i++) {
        cost += diff[i];
    }
    cout << cost;
    return 0;
}
