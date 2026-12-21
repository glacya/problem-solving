// BOJ 29790 - 임스의 메이플컵
// 난이도: Bronze IV
// 푼 날짜: 2023-09-08
// https://www.acmicpc.net/problem/29790

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

int main() {
    fastio;
    
    int n, u, l;
    cin >> n >> u >> l;
    
    if (n >= 1000) {
        if (u >= 8000 || l >= 260) {
            cout << "Very Good";
        }
        else {
            cout << "Good";
        }
    }
    else {
        cout << "Bad";
    }
}
