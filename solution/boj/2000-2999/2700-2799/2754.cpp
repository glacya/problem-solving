// BOJ 2754 - 학점계산
// 난이도: Bronze III
// 푼 날짜: 2023-12-19
// https://www.acmicpc.net/problem/2754

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    string s;
    cin >> s;
    
    double ans = 0.0;
    
    if (s[0] != 'F') {
        ans += (double) (4 - (s[0] - 'A'));
        
        if (s[1] == '+') ans += 0.3;
        else if (s[1] == '-') ans -= 0.3;
    }
    
    cout << fixed;
    cout.precision(1);
    cout << ans;
}
