// BOJ 13075 - Fibonacci Sequence
// 난이도: Gold II
// 푼 날짜: 2023-11-16
// https://www.acmicpc.net/problem/13075

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 1e9;

vector<vector<ll>> mul(vector<vector<ll>> &m1, vector<vector<ll>> &m2) {
    int n = m1.size();
    vector<vector<ll>> m3(n, vector<ll>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                m3[i][j] = (m3[i][j] + m1[i][k] * m2[k][j]) % mod;
            }
        }
    }
    
    return m3;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        ll x;
        cin >> x;
        
        vector<vector<ll>> r = {{1, 0}, {0, 1}};
        vector<vector<ll>> f = {{1, 1}, {1, 0}};
        
        while (x) {
            if (x % 2) r = mul(r, f);
            
            f = mul(f, f);
            
            x /= 2;
        }
        
        cout << r[1][0] << "\n";
    }
}
