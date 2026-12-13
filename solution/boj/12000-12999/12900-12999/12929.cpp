// BOJ 12929 - 빌딩 높이
// 난이도: Gold II
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/12929

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    ll n, k;
    cin >> n >> k;
    
    int m;
    cin >> m;
    
    if (m == 0) {
        cout << (n - 1) * k;
        return 0;
    }
    
    vector<ll> x(m + 1);
    vector<ll> t(m + 1);
    vector<ll> pm(m + 1);
    x[0] = 1;
    
    for (int i = 1; i <= m; i++) {
        cin >> x[i];
    }
    
    for (int i = 1; i <= m; i++) {
        cin >> t[i];
    }
    
    if (x[1] == 1) t[1] = 0;
    
    for (int i = 1; i <= m; i++) {
        ll d = x[i] - x[i - 1];
        
        pm[i] = min(pm[i - 1] + d * k, t[i]);
        
        for (int j = i - 1; j >= 1; j--) {
            ll dj = x[j + 1] - x[j];
            
            if (pm[j] - dj * k > pm[j + 1]) {
                pm[j] = pm[j + 1] + dj * k;
            }
            else break;
        }
    }
    
    // for (int i = 1; i <= m; i++) {
    //     cout << pm[i] << " ";
    // }
    // cout << "\n";
    
    ll global_max = pm[m] + (n - x[m]) * k;
    
    for (int i = 1; i <= m; i++) {
        ll d = x[i] - x[i - 1];
        ll pdiff = pm[i] - pm[i - 1];
        
        if (d == 0) continue;
        
        ll l1 = (pm[i - 1] - pm[i] + k * d) / (k * 2);
        ll l2 = (pm[i] - pm[i - 1] + k * d) / (k * 2);
        
        ll h1 = pm[i] + k * l1;
        ll h2 = pm[i - 1] + k * l2;
        
        global_max = max(global_max, max(h1, h2));
    }
    
    cout << global_max;
}
