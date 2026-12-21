// BOJ 29700 - 우당탕탕 영화예매
// 난이도: Silver IV
// 푼 날짜: 2023-09-09
// https://www.acmicpc.net/problem/29700

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<string> seat(n);
    for (int i = 0; i < n; i++) {
        cin >> seat[i];
    }
    
    if (m < k) {
        cout << 0;
        return 0;
    }
    
    int cases = 0;
    for (int i = 0; i < n; i++) {
        int ones = 0;
        for (int j = 0; j < k; j++) {
            if (seat[i][j] == '1') ones++;
        }
        
        if (ones == 0) cases++;
        
        for (int j = 1; j + k - 1 < m; j++) {
            if (seat[i][j - 1] == '1') ones--;
            
            if (seat[i][j + k - 1] == '1') ones++;
            
            if (ones == 0) cases++;
        }
    }
    cout << cases;
    
    return 0;
}
