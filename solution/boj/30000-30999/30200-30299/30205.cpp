// BOJ 30205 - 전역 임무
// 난이도: Silver II
// 푼 날짜: 2023-10-07
// https://www.acmicpc.net/problem/30205

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;

    int n, m;
    ll px;
    
    cin >> n >> m >> px;
    
    xll p = px;
    
    for (int i = 0; i < n; i++) {
        int items = 0;
        vector<xll> f(m);
        for (int j = 0; j < m; j++) {
            ll d;
            cin >> d;
            f[j] = d;
            
            if (f[j] < 0) {
                f[j] = 0;
                items++;
            }
        }
        sort(f.begin(), f.end());
        
        for (int j = 0; j < m; j++) {
            if (p >= f[j]) {
                p += f[j];
            }
            else {
                while (items > 0 && p < f[j]) {
                    p *= 2;
                    items--;
                }
                
                if (p < f[j]) {
                    cout << 0;
                    return 0;
                }
                else p += f[j];
            }
        }
        
        while (items > 0) {
            p *= 2;
            items--;
        }
    }
    cout << 1;
    return 0;
}
