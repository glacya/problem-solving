// BOJ 14289 - 본대 산책 3
// 난이도: Platinum V
// 푼 날짜: 2023-11-11
// https://www.acmicpc.net/problem/14289

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 1e9 + 7;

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
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<ll>> matrix(n, vector<ll>(n));
    vector<vector<ll>> f(n, vector<ll>(n));
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        matrix[u - 1][v - 1] = 1;
        matrix[v - 1][u - 1] = 1;
    }
    
    for (int i = 0; i < n; i++) {
        f[i][i] = 1;
    }
    
    int d;
    cin >> d;
    
    while (d) {
        if (d % 2) f = mul(f, matrix);
        
        matrix = mul(matrix, matrix);
        
        d /= 2;
    }
    
    cout << f[0][0];
}
