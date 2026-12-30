// BOJ 13306 - 트리
// 난이도: Platinum IV
// 푼 날짜: 2026-12-30
// https://www.acmicpc.net/problem/13306

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> dsu;

int find(int v) {
    if (v == dsu[v]) return v;
    else return dsu[v] = find(dsu[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);

    if (p1 < p2) swap(p1, p2);

    dsu[p1] = dsu[p2];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    dsu = vector<int>(n + 1);

    iota(dsu.begin(), dsu.end(), 0);

    vector<int> parent(n + 1);
    vector<bool> query_answer(q);

    for (int i = 2; i <= n; i++) {
        cin >> parent[i];
    }

    vector<pair<int, int>> queries(q + n - 1);

    for (int k = 0; k < q + n - 1; k++) {
        int x;
        cin >> x;

        if (x == 1) {
            // Query.
            int c, d;
            cin >> c >> d;
            queries[k] = make_pair(c, d);
        }
        else {
            // Edge reconstruction.
            int b;
            cin >> b;
            queries[k] = make_pair(b, -1);
        }
    }

    for (int i = q + n - 2, qi = q; i >= 0; i--) {
        int a = queries[i].first;
        int b = queries[i].second;

        if (b == -1) {
            // Edge reconstruction
            unite(a, parent[a]);
            // cerr << format("Unite {} and {}\n", a, parent[a]);
        }
        else {
            // Query
            query_answer[--qi] = find(a) == find(b);
            // cerr << format("Query {} and {}: {} vs {}\n", a, b, find(a), find(b));
        }
    }

    for (int i = 0; i < q; i++) {
        cout << (query_answer[i] ? "YES\n" : "NO\n");
    }

    return 0;
}
