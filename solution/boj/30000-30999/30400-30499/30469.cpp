// BOJ 30469 - 호반우가 학교에 지각한 이유 2
// 난이도: Silver I
// 푼 날짜: 2023-11-04
// https://www.acmicpc.net/problem/30469

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int a, b, n;
    cin >> a >> b >> n;
    
    int ld = b / 10;
    if (ld % 2 == 0 || ld == 5) {
        cout << -1;
        return 0;
    }
    
    string s = to_string(a);
    
    if (a % 10 == 9) s += '7';
    else s += '1';
    
    cout << s << string(n - 5, '1') << b;
}
