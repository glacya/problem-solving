// BOJ 30626 - 심심한 마루
// 난이도: Silver I
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/30626

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 1e9 + 7;

ll power(ll x, ll p) {
    ll r = 1;
    ll f = x;
    
    while (p > 0) {
        if (p % 2) r = (r * f) % mod;
        
        f = (f * f) % mod;
        p /= 2;
    }
    
    return r;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<pair<int, int>> segments(n);
    vector<bool> sensor(360);
    
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        
        int v1 = (540 + a - b) % 360;
        int v2 = (540 + a + b) % 360;
        
        if (b == 180) sensor[a] = true;
        
        if (v1 > v2) v2 += 360;
        
        segments[i] = {v1, v2};
    }
    
    sort(segments.begin(), segments.end());
    
    int left = -1;
    int right = -1;
    
    
    for (int i = 0; i < n; i++) {
        int v1 = segments[i].first;
        int v2 = segments[i].second;
        
        // cout << v1 << ", " << v2 << "\n";
        
        if (v1 > right) {
            left = v1;
            right = v2;
            
            for (int i = left; i <= right; i++) {
                sensor[i % 360] = true;
            }
        }
        else if (v2 > right) {
            for (int i = right; i <= v2; i++) {
                sensor[i % 360] = true;
            }
            
            right = v2;
        }
    }
    
    int ans = 0;
    for (int i = 0; i < 360; i++) {
        if (sensor[i]) ans++;
    }
    
    cout << ans;
}
