// BOJ 24551 - 일이 너무 많아...
// 난이도: Gold III
// 푼 날짜: 2023-09-28
// https://www.acmicpc.net/problem/24551

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

using namespace std;
typedef long long ll;

ll res = 0;

void backtrack(vector<ll> &numbers, ll acc, int li, bool inc, ll n) {
    if (acc > n) return;
    
    ll bads = (acc > 1) ? (n / acc) : 0;
    if (!inc) bads = -bads;
    res += bads;
    
    for (int i = li + 1; i < 8; i++) {
        if (acc > LLONG_MAX / numbers[i]) break;
        backtrack(numbers, acc * numbers[i], i, !inc, n);
    }
}

int main() {
    fastio;
    
    ll n;
    cin >> n;

    vector<ll> numbers(8);
    vector<ll> p = {2, 3, 5, 7, 11, 13, 17, 19};
    
    for (int i = 0; i < 8; i++) {
        numbers[i] = stoll(string(p[i], '1'));
    }
    
    backtrack(numbers, 1, -1, false, n);
    cout << res;
}
