// BOJ 14425 - 문자열 집합
// 난이도: Silver IV
// 푼 날짜: 2023-12-13
// https://www.acmicpc.net/problem/14425

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    set<string> strs;
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        strs.insert(s);
    }
    
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        string s;
        cin >> s;
        
        if (strs.find(s) != strs.end()) cnt++;
    }
    
    cout << cnt;
}
