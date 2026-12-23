// BOJ 5014 - 스타트링크
// 난이도: Silver I
// 푼 날짜: 2026-12-23
// https://www.acmicpc.net/problem/5014

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int f, s, g, u, d;
    cin >> f >> s >> g >> u >> d;

    vector<int> dist(f + 1, 1e9);
    queue<int> q;
    q.push(s);
    dist[s] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        if (v == g) break;

        if (v + u <= f && dist[v + u] > dist[v] + 1) {
            dist[v + u] = dist[v] + 1;
            q.push(v + u);
        }

        if (v - d >= 1 && dist[v - d] > dist[v] + 1) {
            dist[v - d] = dist[v] + 1;
            q.push(v - d);
        }
    }

    if (dist[g] == 1e9) cout << "use the stairs";
    else cout << dist[g];

    return 0;
}
