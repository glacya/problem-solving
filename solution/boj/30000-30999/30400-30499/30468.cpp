// BOJ 30468 - 호반우가 학교에 지각한 이유 1
// 난이도: Bronze IV
// 푼 날짜: 2023-11-04
// https://www.acmicpc.net/problem/30468

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int a, b, c, d, n;
    cin >> a >> b >> c >> d >> n;
    
    cout << max(0, 4 * n - (a + b + c + d));
}
