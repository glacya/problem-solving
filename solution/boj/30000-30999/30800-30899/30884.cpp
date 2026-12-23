// BOJ 30884 - Yeah, but How?
// 난이도: Silver III
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/30884

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll gcd(ll a, ll b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    string s;
    cin >> s;
    
    char last = ' ';
    
    for (char c: s) {
        if (c == '(') {
            if (last == ')') {
                cout << '+';
            }
        }
        else {
            if (last == '(') {
                cout << '1';
            }
        }
        
        last = c;
        cout << c;
    }
}
