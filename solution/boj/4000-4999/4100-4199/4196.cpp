// BOJ 4196 - 도미노
// 난이도: Platinum IV
// 푼 날짜: 2026-12-14
// https://www.acmicpc.net/problem/4196

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int node_id;
int scc_id;
vector<int> node_number;
vector<vector<int>> edges;
stack<int> scc_stack;
vector<int> scc_group;
vector<int> scc_indegree;

int find_scc(int v) {
    node_number[v] = node_id++;
    scc_stack.push(v);

    int highest_node_reachable = node_number[v];

    for (int e: edges[v]) {
        if (node_number[e] == -1) {
            // Not yet visited..
            highest_node_reachable = min(highest_node_reachable, find_scc(e));
        }
        else if (scc_group[e] == -1) {
            // Not yet collected as scc..
            // It can be the higher node we could go.
            highest_node_reachable = min(highest_node_reachable, node_number[e]);
        }
    }

    if (highest_node_reachable == node_number[v]) {
        // My children could reach me, but not the higher ones. A SCC is found.
        
        while (true) {
            int x = scc_stack.top();
            scc_stack.pop();
            scc_group[x] = scc_id;

            // cerr << "Mark node " << x << " as SCC " << scc_id << "\n";

            if (x == v) {
                break;
            }
        }

        scc_id++;
    }

    return highest_node_reachable;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        node_id = 1;
        scc_id = 0;
        scc_group = vector<int>(n + 1, -1);
        node_number = vector<int>(n + 1, -1);
        edges = vector<vector<int>>(n + 1);

        for (int i = 0; i < m; i++) {
            int a, b;
            cin >> a >> b;
            edges[a].push_back(b);
        }

        for (int i = 1; i <= n; i++) {
            if (node_number[i] == -1) {
                find_scc(i);
            }
        }

        scc_indegree = vector<int>(scc_id, 0);

        for (int i = 1; i <= n; i++) {
            for (int v: edges[i]) {
                if (scc_group[i] != scc_group[v]) {
                    scc_indegree[scc_group[v]]++;
                }
            }
        }

        // cerr << "Showing scc group..\n";
        // for (int i = 1; i <= n; i++) {
        //     cerr << scc_group[i] << " ";
        // }
        // cerr << "\n";

        int zero_indegree_scc = 0;

        for (int x: scc_indegree) {
            if (x == 0) zero_indegree_scc++;
        }

        cout << zero_indegree_scc << "\n";
    }

    return 0;
}
