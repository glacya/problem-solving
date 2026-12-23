// BOJ 30685 - 버터 녹이기
// 난이도: Silver II
// 푼 날짜: 2023-11-19
// https://www.acmicpc.net/problem/30685

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<pair<ll, ll>> butter(n);
    
    for (int i = 0; i < n; i++) {
        cin >> butter[i].first >> butter[i].second;
    }
    
    sort(butter.begin(), butter.end());
    
    ll min_time = 1e18;
    for (int i = 1; i < n; i++) {
        pair<ll, ll> b1 = butter[i - 1];
        pair<ll, ll> b2 = butter[i];
        
        ll left_max = b1.second / 2;
        ll right_max = b2.second / 2;
        ll int_len = b2.first - b1.first - 1;
        
        if (left_max + right_max <= int_len) {
            continue;
        }
        else if (left_max * 2 < int_len) {
            min_time = min(min_time, int_len - left_max);
        }
        else if (right_max * 2 < int_len) {
            min_time = min(min_time, int_len - right_max);
        }
        else {
            min_time = min(min_time, int_len / 2);
        }
    }
    
    if (min_time == 1e18) {
        cout << "forever";
    }
    else {
        cout << min_time;
    }
}
