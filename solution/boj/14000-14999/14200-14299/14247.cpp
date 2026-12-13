// BOJ 14247 - 나무 자르기
// 난이도: Silver II
// 푼 날짜: 2023-09-23
// https://www.acmicpc.net/problem/14247

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<ll> growth(n);
    
    ll ans = 0;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        
        ans += x;
    }
    
    for (int i = 0; i < n; i++) {
        cin >> growth[i];
    }
    
    sort(growth.begin(), growth.end());
    
    for (int i = 0; i < n; i++) {
        ans += growth[i] * i;
    }
    cout << ans;
    
    return 0;
}
