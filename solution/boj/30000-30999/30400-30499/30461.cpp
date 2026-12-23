// BOJ 30461 - 낚시
// 난이도: Gold IV
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30461

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m, q;
    cin >> n >> m >> q;
    
    vector<vector<ll>> lake(n, vector<ll>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> lake[i][j];
        }
    }
    
    vector<vector<ll>> p1(n, vector<ll>(m));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0) p1[i][j] = lake[i][j];
            else p1[i][j] = p1[i - 1][j] + lake[i][j];
        }
    }
    
    vector<vector<ll>> p2(n, vector<ll>(m));
    
    for (int x = 0; x < n; x++) {
        p2[x][0] = p1[x][0];
        
        int d = 1;
        while (x + d < n && d < m) {
            p2[x + d][d] = p2[x + d - 1][d - 1] + p1[x + d][d];
            d++;
        }
    }
    
    // cout << "p1:\n";
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) {
    //         cout << p1[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    
    // cout << "p2:\n";
    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) {
    //         cout << p2[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    
    for (int y = 0; y < m; y++) {
        p2[0][y] = p1[0][y];
        
        int d = 1;
        while (d < n && y + d < m) {
            p2[d][y + d] = p2[d - 1][y + d - 1] + p1[d][y + d];
            d++;
        }
    }
    
    while (q--) {
        int u, v;
        cin >> u >> v;
        
        cout << p2[u - 1][v - 1] << "\n";
    }
}
