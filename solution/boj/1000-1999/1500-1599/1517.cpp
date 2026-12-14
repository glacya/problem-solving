// BOJ 1517 - 버블 소트
// 난이도: Platinum V
// 푼 날짜: 2026-12-14
// https://www.acmicpc.net/problem/1517

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

void update(int x, int left, int right, int index, vector<int> &segtree) {
    if (left == right) {
        segtree[index]++;
        return;
    }

    int mid = (left + right) / 2;
    if (x <= mid) update(x, left, mid, 2 * index, segtree);
    else update(x, mid + 1, right, 2 * index + 1, segtree);

    segtree[index] = segtree[2 * index] + segtree[2 * index + 1];
}

// Returns sum of interval [a, b], with searching window of [left, right]
int query(int a, int b, int left, int right, int index, vector<int> &segtree) {
    if (a > b) return 0;

    if (b < left || a > right) {
        return 0;
    }

    if (left >= a && right <= b) {
        return segtree[index];
    }

    int mid = (left + right) / 2;
    return query(a, b, left, mid, 2 * index, segtree) 
        + query(a, b, mid + 1, right, 2 * index + 1, segtree);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int>> values(n);

    for (int i = 0; i < n; i++) {
        cin >> values[i].second;
        values[i].first = i;
    }

    sort(values.begin(), values.end(), [](const pair<int, int> &p1, const pair<int, int> &p2) {
        return p1.second < p2.second;
    });

    // Compress coordinates.
    int prev_value = -2e9;
    int compressed = 0;

    for (int i = 0; i < n; i++) {
        if (values[i].second == prev_value) {
            values[i].second = compressed;
        }
        else {
            prev_value = values[i].second;
            values[i].second = ++compressed;
        }
    }

    sort(values.begin(), values.end());

    vector<int> segment_tree(4 * (compressed + 1));
    ll ans = 0;

    for (int i = 0; i < n; i++) {
        update(values[i].second, 1, compressed, 1, segment_tree);
        ans += (ll) query(values[i].second + 1, compressed, 1, compressed, 1, segment_tree);
    }
    
    cout << ans;

    return 0;
}
