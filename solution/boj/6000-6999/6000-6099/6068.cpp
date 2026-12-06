// BOJ 6068 - 시간 관리하기
// 난이도: Gold V
// 푼 날짜: 2025-02-04
// https://www.acmicpc.net/problem/6068

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

int main() {
    fastio;

    int n;
    cin >> n;

    vector<pair<ll, ll>> tasks(n);

    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;

        tasks[i] = make_pair(a, b);
    }

    auto comparator = [](pair<ll, ll> a, pair<ll, ll> b) {
        return a.second > b.second;
    };

    sort(tasks.begin(), tasks.end(), comparator);

    ll result = tasks[0].second;
    for (int i = 0; i < n; i++) {
        result = min(tasks[i].second, result) - tasks[i].first;

        if (result < 0) {
            cout << -1;
            return 0;
        }
    }

    cout << result;
}
