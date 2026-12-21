// BOJ 20303 - 할로윈의 양아치
// 난이도: Gold II
// 푼 날짜: 2023-06-26
// https://www.acmicpc.net/problem/20303

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int parent(vector<int> &djset, int index) {
    if (djset[index] == index) return index;
    return djset[index] = parent(djset, djset[index]);
}

void union_parent(vector<int> &djset, int i1, int i2) {
    int p1 = parent(djset, i1);
    int p2 = parent(djset, i2);
    
    djset[p1] = p2;
}

bool comp(pair<int, int> p1, pair<int, int> p2) {
    return p1.first < p2.first;
}

int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    
    vector<int> djset(n + 1);
    vector<int> candy(n + 1);
    
    for (int i = 1; i <= n; i++) {
        djset[i] = i;
        cin >> candy[i];
    }
    
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        union_parent(djset, a, b);
    }
    
    unordered_map<int, pair<int, int>> group;
    for (int i = 1; i <= n; i++) {
        int p = parent(djset, djset[i]);
        if (group.find(p) == group.end()) {
            group[p] = make_pair(0, 0);
        }
        group[p].first++;
        group[p].second += candy[i];
    }

    vector<pair<int, int>> group_vectors;
    vector<int> dp(k);
    
    for (auto p: group) {
        group_vectors.push_back(p.second);
    }
    // sort(group_vectors.begin(), group_vectors.end(), comp);
    
    for (auto g: group_vectors) {
        // cout << "On group " << g.first << " " << g.second << "\n";
        for (int i = k - 1; i >= g.first; i--) {
            dp[i] = max(dp[i], dp[i - g.first] + g.second);
        }
        
        // for (auto x: dp) {
        //     cout << x << " ";
        // }
        // cout << "\n";
    }
    cout << dp[k - 1];

    return 0;
}
