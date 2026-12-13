// BOJ 13021 - 공 색칠하기
// 난이도: Silver I
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/13021

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    vector<int> recent_color(n + 1);
    
    for (int i = 1; i <= k; i++) {
        int l, r;
        cin >> l >> r;
        
        for (int j = l; j <= r; j++) {
            recent_color[j] = i;
        }
    }
    
    vector<bool> appeared(n + 1);
    int distincts = 0;
    
    for (int i = 1; i <= n; i++) {
        if (recent_color[i] > 0 && !appeared[recent_color[i]]) {
            appeared[recent_color[i]] = true;
            distincts++;
        }
    }
    
    cout << (1LL << distincts);
    
    return 0;
}
