// BOJ 21384 - Average distance
// 난이도: Platinum V
// 푼 날짜: 2026-12-07
// https://www.acmicpc.net/problem/21384

#include <bits/stdc++.h>
#include <ios>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<vector<pair<int, ll>>> edges;
vector<ll> subtree_size;
vector<bool> visited;

void fill_subtree_size(int vertex) {
    for (auto &p: edges[vertex]) {
        if (!visited[p.first]) {
            visited[p.first] = true;
            fill_subtree_size(p.first);

            subtree_size[vertex] += subtree_size[p.first];
        }
    }
}

ll dist_sum(int vertex) {
    ll final_value = 0;
    ll n = (ll) subtree_size.size();

    for (auto &p: edges[vertex]) {
        int next = p.first;
        if (!visited[next]) {
            visited[next] = true;

            // cout << format("Calculating value of edge {} -> {}: [{} * {} * {}]\n", vertex, next, p.second, (n - subtree_size[next]), subtree_size[next]);

            final_value += p.second * (n - subtree_size[next]) * subtree_size[next];

            final_value += dist_sum(next);
        }
    }

    return final_value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    cout << fixed << setprecision(8);

    while (t--) {
        int n;
        cin >> n;

        edges = vector<vector<pair<int, ll>>>(n);
        subtree_size = vector<ll>(n, 1);
        visited = vector<bool>(n, false);

        for (int i = 1; i < n; i++) {
            int x, y;
            ll d;
            cin >> x >> y >> d;

            edges[x].push_back(make_pair(y, d));
            edges[y].push_back(make_pair(x, d));
        }

        visited[0] = true;
        fill_subtree_size(0);

        visited = vector<bool>(n, false);
        visited[0] = true;

        ll distance_sum = dist_sum(0);
        ld result = (ld) distance_sum / (ld) (n * (n - 1)) * 2.0;

        cout << result << "\n";
    }

    return 0;
}
