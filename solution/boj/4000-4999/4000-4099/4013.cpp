// BOJ 4013 - ATM
// 난이도: Platinum II
// 푼 날짜: 2026-12-15
// https://www.acmicpc.net/problem/4013

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int node_id;
int scc_id;
vector<int> node_number;
vector<vector<int>> edges;
vector<vector<int>> components;
stack<int> scc_stack;
vector<int> node_scc_number;
vector<unordered_set<int>> scc_edges;
vector<unordered_set<int>> scc_rev_edges;
vector<int> scc_money_sum;
vector<int> scc_indeg;
vector<int> scc_outdeg;
vector<bool> has_restaurant;
vector<int> money;

int find_scc(int v) {
    node_number[v] = node_id++;
    scc_stack.push(v);

    int hr = node_number[v];

    for (int e: edges[v]) {
        if (node_number[e] == -1) {
            hr = min(hr, find_scc(e));
        }
        else if (node_scc_number[e] == -1) {
            hr = min(hr, node_number[e]);
        }
    }

    if (hr == node_number[v]) {
        vector<int> scc_nodes;

        while (!scc_stack.empty()) {
            int x = scc_stack.top();
            scc_stack.pop();
            scc_nodes.push_back(x);
            node_scc_number[x] = scc_id;

            if (x == v) break;
        }

        // cerr << format("Constructed SCC {} with elements\n", scc_id);

        // for (int x: scc_nodes) {
        //     cerr << x << " ";
        // }
        // cerr << "\n";

        scc_id++;
        components.push_back(scc_nodes);
    }

    return hr;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    node_id = 1;
    scc_id = 0;

    node_number = vector<int>(n + 1, -1);
    node_scc_number = vector<int>(n + 1, -1);
    money = vector<int>(n + 1);
    edges = vector<vector<int>>(n + 1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        edges[a].push_back(b);
    }

    for (int i = 1; i <= n; i++) {
        cin >> money[i];

        if (node_number[i] == -1) {
            find_scc(i);
        }
    }

    scc_indeg = vector<int>(scc_id);
    scc_outdeg = vector<int>(scc_id);
    scc_money_sum = vector<int>(scc_id);
    has_restaurant = vector<bool>(scc_id);
    scc_edges = vector<unordered_set<int>>(scc_id);
    scc_rev_edges = vector<unordered_set<int>>(scc_id);

    for (int i = 1; i <= n; i++) {
        scc_money_sum[node_scc_number[i]] += money[i];
    }

    for (int i = 1; i <= n; i++) {
        for (int next: edges[i]) {
            int scc_in = node_scc_number[i];
            int scc_out = node_scc_number[next];

            if (scc_in != scc_out) {
                if (scc_edges[scc_in].find(scc_out) == scc_edges[scc_in].end()) {
                    // cerr << format("SCC edge created: {} -> {}\n", scc_in, scc_out);
                    scc_edges[scc_in].insert(scc_out);
                    scc_rev_edges[scc_out].insert(scc_in);
                }
            }
        }
    }

    int s, p;
    cin >> s >> p;

    for (int i = 0; i < p; i++) {
        int x;
        cin >> x;

        has_restaurant[node_scc_number[x]] = true;
    }

    queue<int> q;
    vector<bool> visited(scc_id);
    int init = node_scc_number[s];
    q.push(init);

    visited[init] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        // cerr << format("Traveling SCC {}\n", v);

        for (int next: scc_edges[v]) {
            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }

    // Now, do dp on DAG!! First, compute indegree of components which are reachable from SCC containing `s`.
    for (int i = 0; i < scc_id; i++) {
        for (int next: scc_edges[i]) {
            if (visited[i] && visited[next]) {
                scc_indeg[next]++;
                scc_outdeg[i]++;
            }
        }
    }

    vector<int> dp(scc_id);
    q.push(init);
    dp[init] = scc_money_sum[init];

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        // cerr << format("Forward pass: dp[{}] = {}\n", v, dp[v]);

        for (int next: scc_edges[v]) {
            if (!visited[next]) continue;

            dp[next] = max(dp[next], dp[v] + scc_money_sum[next]);

            if (--scc_indeg[next] == 0) {
                q.push(next);
            }
        }
    }
    
    // Final reverse-toposort!!
    for (int i = 0; i < scc_id; i++) {
        if (visited[i] && scc_outdeg[i] == 0) q.push(i);
    }

    int final_ans = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        
        // cerr << format("Backward pass: {}\n", v);

        if (has_restaurant[v]) {
            final_ans = max(final_ans, dp[v]);
            continue;
        }

        for (int prev: scc_rev_edges[v]) {
            if (--scc_outdeg[prev] == 0) {
                q.push(prev);
            }
        }
    }

    cout << final_ans;

    return 0;
}
