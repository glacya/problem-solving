// BOJ 25341 - 인공 신경망
// 난이도: Gold III
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/25341

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m, q;
    cin >> n >> m >> q;
    
    vector<vector<ll>> mat1(n + 1, vector<ll>(m));
    
    for (int p = 0; p < m; p++) {
        int c;
        cin >> c;
        
        vector<int> ind(c);
        for (int i = 0; i < c; i++) {
            int x;
            cin >> x;
            
            ind[i] = x - 1;
        }
        
        for (int i = 0; i < c; i++) {
            ll w;
            cin >> w;
            
            mat1[ind[i]][p] = w;
        }
        
        ll b;
        cin >> b;
        
        mat1[n][p] = b;
    }
    
    vector<vector<ll>> mat2(m, vector<ll>(1));
    
    for (int i = 0; i < m; i++) {
        cin >> mat2[i][0];
    }
    
    vector<vector<ll>> mat_final(n + 1, vector<ll>(1));
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j < m; j++) {
            mat_final[i][0] += mat1[i][j] * mat2[j][0];
        }
    }
    
    ll final_bias;
    cin >> final_bias;
    
    while (q--) {
        vector<ll> input(n + 1);
        input[n] = 1;
        
        for (int i = 0; i < n; i++) {
            cin >> input[i];
        }
        
        ll res = final_bias;
        for (int i = 0; i <= n; i++) {
            res += input[i] * mat_final[i][0];
        }
        
        cout << res << "\n";
    }
}
