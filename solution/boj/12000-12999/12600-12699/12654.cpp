// BOJ 12654 - Collecting Cards (Large)
// 난이도: Gold I
// 푼 날짜: 2023-11-20
// https://www.acmicpc.net/problem/12654

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    cout << fixed;
    cout.precision(7);
    
    vector<vector<double>> comb(41, vector<double>(41, -1.0));
    
    for (int i = 0; i <= 40; i++) {
        for (int j = 0; j <= i; j++) {
            if (j == 0 || j == i) {
                comb[i][j] = 1.0;
            }
            else {
                comb[i][j] = comb[i - 1][j] + comb[i - 1][j - 1];
            }
        }
    }
    
    for (int tc = 1; tc <= t; tc++) {
        int c, n;
        cin >> c >> n;
        
        if (c == n) {
            cout << "Case #" << tc << ": " << "1.0000000\n";
            continue;
        }
        
        double te = 0.0;
        int trials = 700;
        vector<vector<double>> probs(trials, vector<double>(c + 1));
        probs[1][n] = 1.0;

        for (int i = 2; i < trials; i++) {
            for (int j = 0; j < c; j++) {
                double p = probs[i - 1][j];
                if (p == 0.0) continue;
                
                for (int k = 0; k <= n && j + k <= c; k++) {
                    probs[i][j + k] += p * (comb[j][n - k] * comb[c - j][k]) / comb[c][n];
                }
            }
            te += (double) i * probs[i][c];
        }
        
        cout << "Case #" << tc << ": " << te << "\n";
    }
}
