// BOJ 30455 - 이제는 더 이상 물러날 곳이 없다
// 난이도: Bronze I
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30455

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    if (n % 2) cout << "Goose";
    else cout << "Duck";
}
