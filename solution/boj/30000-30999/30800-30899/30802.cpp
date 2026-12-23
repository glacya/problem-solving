// BOJ 30802 - 웰컴 키트
// 난이도: Bronze III
// 푼 날짜: 2023-11-26
// https://www.acmicpc.net/problem/30802

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> sz(6);
    
    int sets = 0;
    for (int i = 0; i < 6; i++) {
        cin >> sz[i];
    }
    
    int s, p;
    cin >> s >> p;
    for (int i = 0; i < 6; i++) {
        sets += sz[i] / s;
        
        if (sz[i] % s) sets++;
    }
    
    cout << sets << "\n" << n / p << " " << n % p;
}
