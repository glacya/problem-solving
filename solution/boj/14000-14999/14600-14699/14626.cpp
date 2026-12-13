// BOJ 14626 - ISBN
// 난이도: Bronze I
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/14626

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

int main() {
    fastio;

    string isbn;
    cin >> isbn;

    int acc = 0;
    bool times3 = false;

    for (int i = 0; i < 13; i++) {
        if (isbn[i] == '*') {
            times3 = i % 2;
            continue;
        }

        if (i % 2 == 0) {
            acc = (acc + (isbn[i] - '0')) % 10;
        }
        else {
            acc = (acc + 3 * (isbn[i] - '0')) % 10;
        }
    }

    if (times3) {
        cout << (7 * (10 - acc)) % 10;
    }
    else {
        cout << (10 - acc) % 10;
    }
}
