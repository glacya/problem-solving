// BOJ 28707 - 배열 정렬
// 난이도: Gold I
// 푼 날짜: 2026-12-21
// https://www.acmicpc.net/problem/28707

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int operate(int vertex, int l, int r, int n) {
    int result = 0;
    vector<int> value(n);

    for (int i = n - 1; i >= 0; i--) {
        value[i] = vertex % 10;
        vertex /= 10;
    }

    swap(value[l - 1], value[r - 1]);

    for (int i = 0; i < n; i++) {
        result *= 10;
        result += value[i];
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    int init = 0;
    int goal = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        init *= 10;
        init += (a[i] % 10);
    }

    sort(a.begin(), a.end());

    for (int i = 0; i < n; i++) {
        goal *= 10;
        goal += (a[i] % 10);
    }

    int m;
    cin >> m;

    vector<tuple<int, int, int>> operations(m);

    for (int i = 0; i < m; i++) {
        int l, r, c;
        cin >> l >> r >> c;

        operations[i] = make_tuple(l, r, c);
    }

    // cerr << format("init = {}, goal = {}\n", init, goal);

    unordered_map<int, int> dist;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[init] = 0;
    pq.push(make_pair(0, init));

    while (!pq.empty()) {
        auto p = pq.top();
        pq.pop();

        int curr_dist = p.first;
        int v = p.second;

        if (v == goal) break;

        if (dist[v] < curr_dist) continue;

        // cerr << format("Visiting node {}\n", v);

        for (auto &op: operations) {
            int l, r, c;
            tie(l, r, c) = op;

            int next = operate(v, l, r, n);

            if (dist.find(next) != dist.end() && dist[next] <= curr_dist + c) continue;

            // cerr << format("\tPush {}, dist[{}] = {}\n", next, next, curr_dist + c);

            dist[next] = curr_dist + c;
            pq.push(make_pair(curr_dist + c, next));
        }
    }

    if (dist.find(goal) == dist.end()) cout << -1;
    else cout << dist[goal];

    return 0;
}
