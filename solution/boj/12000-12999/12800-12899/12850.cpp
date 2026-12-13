// BOJ 12850 - 본대 산책2
// 난이도: Platinum V
// 푼 날짜: 2023-11-09
// https://www.acmicpc.net/problem/12850

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 1e9 + 7;

vector<vector<ll>> mul(vector<vector<ll>> &m1, vector<vector<ll>> &m2) {
    vector<vector<ll>> m3(8, vector<ll>(8));
    
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                m3[i][j] = (m3[i][j] + (m1[i][k] * m2[k][j]) % mod) % mod;
            }
        }
    }
    
    return m3;
}

int main() {
    fastio;
    
    ll d;
    cin >> d;
    
    vector<vector<ll>> base = {
        {0, 1, 1, 0, 0, 0, 0, 0},
        {1, 0, 1, 1, 0, 0, 0, 0},
        {1, 1, 0, 1, 0, 1, 0, 0},
        {0, 1, 1, 0, 1, 1, 0, 0},
        {0, 0, 0, 1, 0, 1, 1, 0},
        {0, 0, 1, 1, 1, 0, 0, 1},
        {0, 0, 0, 0, 1, 0, 0, 1},
        {0, 0, 0, 0, 0, 1, 1, 0}
    };
    
    vector<vector<ll>> result(8, vector<ll>(8));
    
    for (int i = 0; i < 8; i++) {
        result[i][i] = 1;
    }
    
    while (d) {
        if (d % 2) {
            result = mul(result, base);
        }
        
        base = mul(base, base);
        
        d /= 2;
    }
    
    cout << result[0][0];
}
