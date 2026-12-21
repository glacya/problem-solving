// BOJ 29156 - 탭 UI
// 난이도: Silver II
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/29156

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<ll> prefix(n + 1);
    vector<ll> tabs(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> tabs[i];
        prefix[i] = prefix[i - 1] + tabs[i];
    }
    
    ll L, Q;
    cin >> L >> Q;
    
    cout << fixed;
    cout.precision(2);
    
    while (Q--) {
        int t;
        cin >> t;
        
        ll rpf = prefix[n] - prefix[t];
        ll lpf = prefix[t - 1];
        
        if (rpf * 2 + tabs[t] < L) {
            if (prefix[n] >= L)
                cout << (double)(prefix[n] - L) << "\n";
            else 
                cout << "0.00\n";
        }
        else if (lpf * 2 + tabs[t] < L) {
            cout << "0.00\n";
        }
        else {
            double x = (double) prefix[t - 1];
            x += (double) (tabs[t] - L) / 2.0;
            cout << x << "\n";
        }
    }
    
    return 0;
}
