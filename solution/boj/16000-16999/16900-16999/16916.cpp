// BOJ 16916 - 부분 문자열
// 난이도: Bronze II
// 푼 날짜: 2023-11-25
// https://www.acmicpc.net/problem/16916

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;

    string s, p;
    cin >> s >> p;
    
    int n = s.size();
    int m = p.size();
    vector<int> fail(m);
    
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && p[i] != p[j]) {
            j = fail[j - 1];
        }
        
        if (p[i] == p[j]) {
            fail[i] = ++j;
        }
    }
    
    for (int i = 0, j = 0; i < n; i++) {
        while (j > 0 && s[i] != p[j]) {
            j = fail[j - 1];
        }
        
        if (s[i] == p[j]) {
            j++;
            
            if (j == m) {
                cout << 1;
                return 0;
            }
        }
    }
    
    cout << 0;
}
