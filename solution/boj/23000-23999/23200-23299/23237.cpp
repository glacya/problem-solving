// BOJ 23237 - How Many Subtrees?
// 난이도: Gold IV
// 푼 날짜: 2023-07-08
// https://www.acmicpc.net/problem/23237

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef long long ll;

pair<ll, ll> count_subtrees(vector<vector<int>> &tree, vector<bool> &visited, int current) {
    visited[current] = true;
    
    ll has_root = 0;
    ll no_root = 0;
    
    // cout << "count_subtrees(" << current << ")\n";
    
    vector<pair<ll, ll>> cases_subtree;
    for (int child: tree[current]) {
        if (!visited[child]) {
            pair<ll, ll> sub_count = count_subtrees(tree, visited, child);
            no_root += (sub_count.first + sub_count.second);
            cases_subtree.push_back(sub_count);
        } 
    }
    
    for (int v = 0; v < (1 << ((int) cases_subtree.size())); v++) {
        ll this_case = 1;
        for (int i = 0; i < (int) cases_subtree.size(); i++) {
            int bitmask = 1 << i;
            if (bitmask & v) {
                this_case *= cases_subtree[i].first;
            }
        }
        has_root += this_case;
    }
    // cout << "count_subtrees(" << current << ") result: " << has_root << " " << no_root << "\n";
    
    return make_pair(has_root, no_root);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t = 1;
    while (1) {
        int v;
        cin >> v;
        
        if (v == 0) break;
        
        vector<vector<int>> tree(v);
        vector<bool> visited(v);
        
        for (int i = 1; i < v; i++) {
            int x, y;
            cin >> x >> y;
            
            tree[x].push_back(y);
            tree[y].push_back(x);
        }
        
        pair<ll, ll> result = count_subtrees(tree, visited, 0);
        cout << "Case " << t << ": " << (result.first + result.second) << "\n";
        
        t++;
    }
    
    return 0;
}
