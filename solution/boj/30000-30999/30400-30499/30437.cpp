// BOJ 30437 - Factor-Full Tree
// 난이도: Platinum V
// 푼 날짜: 2026-12-26
// https://www.acmicpc.net/problem/30437

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> max_depth;
vector<vector<int>> edges;
vector<int> parent;
vector<ll> label;

vector<ll> primes = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 
    37, 41, 43, 47, 53, 59, 61, 67, 71, 
    73, 79, 83, 89, 97, 101, 103, 107, 109, 113,
    127, 131, 137, 139, 149, 151, 157, 163, 167,
    173, 179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263, 269,
    271, 277, 281
};

void dfs_preprocess(int v, int p) {
    parent[v] = p;

    for (int next: edges[v]) {
        if (parent[v] == next) continue;

        dfs_preprocess(next, v);

        max_depth[v] = max(max_depth[v], max_depth[next]);
    }

    max_depth[v]++;
    // cerr << format("max_depth[{}] = {}, factor_count[{}] = {}\n", v, max_depth[v], v, factor_count[v]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    max_depth = vector<int>(n + 1);
    edges = vector<vector<int>>(n + 1);
    parent = vector<int>(n + 1);
    label = vector<ll>(n + 1);

    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;

        edges[a].push_back(b);
        edges[b].push_back(a);
    }

    dfs_preprocess(1, 0);

    auto cmp = [&](int a, int b) {
        if (max_depth[a] == max_depth[b]) return a > b;
        return max_depth[a] < max_depth[b];
    };

    vector<int> allocated(n + 1, -1);
    vector<int> prime_factor(n + 1, -1);
    priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);

    label[0] = 1;
    label[1] = 1;
    prime_factor[1] = 2;
    
    for (int next: edges[1]) {
        if (next != 0) pq.push(next);
    }

    int pi = 1;

    while (!pq.empty()) {
        int v = pq.top();
        pq.pop();

        int p = parent[v];

        // cerr << format("Dealing with node {} with parent {}\n", v, p);

        if (allocated[p] == -1) {
            allocated[p] = prime_factor[p];
            prime_factor[v] = prime_factor[p];

            // cerr << format("allocated[{}] = {}, prime_factor[{}] = {}\n", p, prime_factor[p], v, prime_factor[v]);
        }
        else {
            prime_factor[v] = primes[pi++];
            
            // cerr << format("prime_factor[{}] = {}\n", v, prime_factor[v]);
        }

        label[v] = label[p] * prime_factor[v];

        // cerr << format("label[{}] = {} * {} = {}\n", v, label[p], prime_factor[v], label[v]);

        for (int next: edges[v]) {
            if (p == next) continue;

            // cerr << format("Pushed {}\n", next);
            pq.push(next);
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << label[i] << " ";
    }

    return 0;
}
