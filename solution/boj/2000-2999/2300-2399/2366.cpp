// BOJ 2366 - 이진트리 그리기
// 난이도: Gold II
// 푼 날짜: 2026-11-26
// https://www.acmicpc.net/problem/2366

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <map>
#include <cmath>

using namespace std;
using ll = long long;
using ld = long double;

class Node {
    public:
    int left = -1;
    int right = -1;

    Node() {}
    Node(int l, int r): left(l), right(r) {}
    Node(int l): left(l), right(-1) {}
};

int construct_tree(int left, int right, vector<int> &inorder, vector<Node> &tree) {
    if (left > right) {
        return -1;
    }

    int minimum = 99999999;
    int min_index = -1;

    for (int i = left; i <= right; i++) {
        if (minimum > inorder[i]) {
            minimum = inorder[i];
            min_index = i;
        }
    }

    int left_min = construct_tree(left, min_index - 1, inorder, tree);
    int right_min = construct_tree(min_index + 1, right, inorder, tree);

    tree[minimum].left = left_min;
    tree[minimum].right = right_min;

    return minimum;
}

vector<pair<int, int>> optimal_rect(int v, vector<Node> &tree) {
    if (v == -1) return {make_pair(0, 0)};

    vector<pair<int, int>> lvs = optimal_rect(tree[v].left, tree);
    vector<pair<int, int>> rvs = optimal_rect(tree[v].right, tree);

    // Limit the pairs so that the condition (first <= second) is satisfied.
    map<int, int> pair_storage;

    // cout << "optimal_rect(" << v << "): View storages..\n";

    for (auto &lv: lvs) {
        for (auto &rv: rvs) {
            // cout << "LV: " << lv.first << ", " << lv.second << " | RV : " << rv.first << ", " << rv.second << "\n";

            // 8 cases for each (lv, rv) set.
            // c1~c4: lv is put inside
            //  c1~c2: lv.first is x-side length
            //   c1: rv.first is x-side length
            //   c2: rv.first is y-side length
            //  c3~c4: lv.first is y-side length
            // c5~c8: rv is put inside
            pair<int, int> c1 = make_pair(max(1, lv.first) + rv.first, max(lv.second + 1, rv.second));
            pair<int, int> c2 = make_pair(max(1, lv.first) + rv.second, max(lv.second + 1, rv.first));
            pair<int, int> c3 = make_pair(max(1, lv.second) + rv.first, max(lv.first + 1, rv.second));
            pair<int, int> c4 = make_pair(max(1, lv.second) + rv.second, max(lv.first + 1, rv.first));

            pair<int, int> c5 = make_pair(max(rv.first + 1, lv.first), max(1, rv.second) + lv.second);
            pair<int, int> c6 = make_pair(max(rv.first + 1, lv.second), max(1, rv.second) + lv.first);
            pair<int, int> c7 = make_pair(max(rv.second + 1, lv.first), max(1, rv.first) + lv.second);
            pair<int, int> c8 = make_pair(max(rv.second + 1, lv.second), max(1, rv.first) + lv.first);

            for (auto ps: {c1, c2, c3, c4, c5, c6, c7, c8}) {
                auto sorted = minmax(ps.first, ps.second);

                // cout << "\tSorted as: " << sorted.first << ", " << sorted.second << "\n";
                
                if (pair_storage.find(sorted.first) == pair_storage.end()) {
                    pair_storage[sorted.first] = sorted.second;
                }
                else {
                    pair_storage[sorted.first] = min(pair_storage[sorted.first], sorted.second);
                }
            }
        }
    }

    // for (auto ps: pair_storage) {
    //     cout << ps.first << " x " << ps.second << "\n";
    // }
    // cout << "\n";

    return vector<pair<int, int>>(pair_storage.begin(), pair_storage.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> inorder(n + 1);
    vector<Node> tree(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> inorder[i];
    }

    // Construct the tree..
    construct_tree(1, n, inorder, tree);

    vector<pair<int, int>> results = optimal_rect(1, tree);
    int answer = 1e9;

    for (auto ps: results) {
        answer = min(answer, ps.first * ps.second);
    }

    cout << answer;
}
