// BOJ 11400 - 단절선
// 난이도: Platinum IV
// 푼 날짜: 2026-12-15
// https://www.acmicpc.net/problem/11400

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int node_id;
vector<int> node_number;
vector<vector<int>> edges;
stack<pair<int, int>> bcc_stack;
vector<vector<pair<int, int>>> components;

int find_bcc(int v, int parent) {
    // cerr << format("find_bcc({}, {})\n", v, parent);

    node_number[v] = node_id++;
    int highest_reachable = node_number[v];

    for (int e: edges[v]) {
        // Skip direct parent case.
        if (e == parent) continue;
        
        // Not yet visited edge.. collect it.
        if (node_number[v] > node_number[e]) {
            bcc_stack.push(make_pair(v, e));
        }

        if (node_number[e] > 0) {
            // Visited node. See how high the neighbor could go.
            highest_reachable = min(highest_reachable, node_number[e]);
        }
        else {
            // Not yet visited node!
            int neighbor_record = find_bcc(e, v);
            highest_reachable = min(highest_reachable, neighbor_record);

            if (neighbor_record >= node_number[v]) {
                // BCC found.
                vector<pair<int, int>> bcc_edges;

                while (!bcc_stack.empty()) {
                    pair<int, int> p = bcc_stack.top();
                    bcc_stack.pop();
                    bcc_edges.push_back(p);

                    if (p.first == v && p.second == e) break;
                }

                components.push_back(bcc_edges);
            }
        }
    }

    return highest_reachable;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int v, e;
    cin >> v >> e;

    node_id = 1;
    node_number = vector<int>(v + 1);
    edges = vector<vector<int>>(v + 1);

    for (int i = 0; i < e; i++) {
        int a, b;
        cin >> a >> b;
        edges[a].push_back(b);
        edges[b].push_back(a);
    }

    for (int i = 1; i <= v; i++) {
        if (node_number[i] == 0) {
            find_bcc(i, -1);
        }
    }

    // for (auto &v: components) {
    //     cerr << "====\n";
    //     for (auto &p: v) {
    //         cerr << format("{} - {}\n", p.first, p.second);
    //     }
    // }

    vector<pair<int, int>> art_edges;

    for (auto &v: components) {
        if (v.size() == 1) {
            art_edges.push_back(minmax(v[0].first, v[0].second));
        }
    }

    sort(art_edges.begin(), art_edges.end());

    cout << art_edges.size() << "\n";

    for (auto &p: art_edges) {
        cout << format("{} {}\n", p.first, p.second);
    }

    return 0;
}
