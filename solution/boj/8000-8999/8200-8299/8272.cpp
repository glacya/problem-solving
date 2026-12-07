// BOJ 8272 - Unlucky
// 난이도: Gold I
// 푼 날짜: 2023-11-08
// https://www.acmicpc.net/problem/8272

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    double s;
    ll w, k;
    cin >> s >> w >> k;
    
    cout << fixed;
    cout.precision(3);
    
    double dist = 0.0;
    ll steps = w / k;
    
    if (w % k) {
        double prev_w = (double) w;
        double y = (double) (w % k);
        double x = (double) (steps * 2 + 1);
        
        // cout << y << ", " << x << "\n";
        
        w = steps * k;
        
        dist += y / x;
        
        if (dist >= s) {
            cout << (prev_w - x * s);
            return 0;
        }
    }
    
    double prev_dist = dist;
    for (ll i = steps; i > 0; i--) {
        double prev_w = (double) (i * k);
        double x = (double) (i * 2 - 1);
        
        dist += (double) k / x;
        
        if (dist >= s) {
            cout << (prev_w - x * (s - prev_dist));
            return 0;
        }
        
        // cout << "Step " << i << ": " << dist << "\n";
        
        prev_dist = dist;
    }
}
