// BOJ 30503 - 방형구 탐색 (Easy)
// 난이도: Bronze I
// 푼 날짜: 2023-11-11
// https://www.acmicpc.net/problem/30503

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> garden(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> garden[i];
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int t, l, r;
        cin >> t >> l >> r;
        
        if (t == 1) {
            int k;
            cin >> k;
            
            int cnt = 0;
            for (int i = l; i <= r; i++) {
                if (garden[i] == k) cnt++;
            }
            
            cout << cnt << "\n";
        }
        else {
            for (int i = l; i <= r; i++) {
                garden[i] = -1;
            }
        }
    }
}
