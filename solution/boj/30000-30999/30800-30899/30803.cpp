// BOJ 30803 - 수도꼭지
// 난이도: Silver IV
// 푼 날짜: 2023-11-26
// https://www.acmicpc.net/problem/30803

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<ll> water(n);
    vector<bool> locked(n);
    
    ll flow = 0;
    for (int i = 0; i < n; i++) {
        cin >> water[i];
        
        flow += water[i];
    }
    
    cout << flow << "\n";
    
    int q;
    cin >> q;
    
    for (int i = 0; i < q; i++) {
        int qt;
        cin >> qt;
        
        if (qt == 1) {
            int i;
            ll x;
            cin >> i >> x;
            i--;
            
            if (!locked[i]) {
                flow += x - water[i];
            }
            
            water[i] = x;
        }
        else {
            int i;
            cin >> i;
            i--;
            
            if (locked[i]) {
                flow += water[i];
            }
            else {
                flow -= water[i];
            }
            locked[i] = !locked[i];
        }
        
        cout << flow << "\n";
    }
}
