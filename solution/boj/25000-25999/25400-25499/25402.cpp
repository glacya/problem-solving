// BOJ 25402 - 트리와 쿼리
// 난이도: Platinum V
// 푼 날짜: 2026-12-22
// https://www.acmicpc.net/problem/25402

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> parent;
vector<vector<int>> edges;
vector<int> ancestor;
vector<int> depth;

int find(int v) {
    if (parent[v] == v) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);

    if (p1 < p2) swap(p1, p2);

    parent[p1] = parent[p2];
}

void dfs(int c, int p, int d) {
    ancestor[c] = p;
    depth[c] = d;

    for (int e: edges[c]) {
        if (e != p)
            dfs(e, c, d + 1);
    }
}

bool cmp(int a, int b) {
    if (depth[a] == depth[b]) return a > b;

    return depth[a] > depth[b];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    parent = vector<int>(n + 1);
    iota(parent.begin(), parent.end(), 0);

    edges = vector<vector<int>>(n + 1);
    ancestor = vector<int>(n + 1);
    depth = vector<int>(n + 1);

    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;

        edges[a].push_back(b);
        edges[b].push_back(a);
    }

    dfs(1, -1, 0);

    // for (int i = 1; i <= n; i++) {
    //     cerr << format("Ancestor of {} is {}\n", i, ancestor[i]);
    // }

    int q;
    cin >> q;

    for (int i = 0; i < q; i++) {
        set<int, bool(*)(int, int)> ks(cmp);

        // cerr << format("Query {}\n", i);
        int k;
        cin >> k;

        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;

            // cerr << format("Inserting {}\n", x);
            ks.insert(x);
        }

        for (int node: ks) {
            // cerr << format("Try uniting {} and {}..\n", node, ancestor[node]);
            if (ancestor[node] >= 1 && ks.contains(ancestor[node])) {
                // cerr << format("United {} and {}\n", node, ancestor[node]);
                unite(node, ancestor[node]);
            }
        }

        unordered_map<int, ll> components;

        for (int node: ks) {
            int p = find(node);

            // cerr << format("\t Node {} is in group {}\n", node, p);

            if (components.contains(p)) {
                components[p]++;
            }
            else {
                components[p] = 1;
            }
        }

        ll pairs = 0;

        for (auto &p: components) {
            pairs += (p.second - 1) * (p.second) / 2;    
        }

        for (int node: ks) {
            parent[node] = node;
        }

        cout << pairs << "\n";
    }

    return 0;
}
