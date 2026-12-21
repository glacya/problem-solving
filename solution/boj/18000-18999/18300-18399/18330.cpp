// BOJ 18330 - Petrol
// 난이도: Bronze IV
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/18330

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

int main() {
    fastio;

    int n, k;
    cin >> n >> k;

    if (n > k + 60) {
        cout << (k + 60) * 1500 + (n - k - 60) * 3000;
    }
    else {
        cout << n * 1500;
    }
}
