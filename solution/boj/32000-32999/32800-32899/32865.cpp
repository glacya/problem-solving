// BOJ 32865 - 컴소인의 크리스마스
// 난이도: Gold V
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/32865

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

bool compare(const pair<ll, ll> &p1, const pair<ll, ll> &p2) {
    return p1.second < p2.second;
}

int main() {
    fastio;

    ll n;
    cin >> n;

    vector<pair<ll, ll>> wrongs(n);

    ll total = 0;
    for (ll i = 0; i < n; i++) {
        ll x;
        cin >> x;

        total += x;

        wrongs[i] = make_pair(i + 1, x);
    }

    if (total != n - 1) {
        cout << "-1";
        return 0;
    }

    sort(wrongs.begin(), wrongs.end(), compare);

    int wdx = 0;

    cout << wrongs[0].first << "\n";

    for (int i = 1; i < n; i++) {
        while (wdx < n && wrongs[wdx].second == 0) {
            wdx++;
        }

        wrongs[wdx].second--;
        cout << wrongs[wdx].first << "\n";

        cout << wrongs[i].first << "\n";
    }
}
