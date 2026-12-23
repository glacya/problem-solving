// BOJ 31403 - $A + B - C$
// 난이도: Bronze IV
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/31403

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

int main() {
    fastio;

    string a, b, c;
    cin >> a >> b >> c;

    cout << stoi(a) + stoi(b) - stoi(c) << "\n";
    cout << stoi(a + b) - stoi(c) << "\n";
}
