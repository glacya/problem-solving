// BOJ 10312 - Lodê
// 난이도: Bronze II
// 푼 날짜: 2026-03-09
// https://www.acmicpc.net/problem/10312

#include <iostream>
#include <vector>
#include <algorithm>

#define ll long long

using namespace std;

vector<ll> weights;

void solve(int case_num)
{
    ll k;
    cin >> k;

    bool no_print = true;

    for (auto it = weights.rbegin(); it != weights.rend(); it++) {
        ll value = *it;

        if (k / value > 0) {
            no_print = false;
        }

        if (!no_print) {
            cout << (k / value) << " ";
        }

        k %= value;
    }

    cout << "\n";
}

int main()
{
    int t;
    cin >> t;

    weights.push_back(1);

    while (weights.back() < 100000000) {
        weights.push_back(weights.back() * 3);
    }

    for (int i = 0; i < t; i++)
    {
        solve(i + 1);
    }
}
