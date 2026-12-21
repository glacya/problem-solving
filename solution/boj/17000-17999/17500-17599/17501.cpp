// BOJ 17501 - 수식 트리
// 난이도: Gold II
// 푼 날짜: 2026-11-26
// https://www.acmicpc.net/problem/17501

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
using ll = long long;
using ld = long double;

class Node {
public:
    char op;
    int left;
    int right;

    Node(char op, int left, int right): op(op), left(left), right(right) {}
};

void traverse(int v, bool positive, vector<Node> &tree, vector<bool> &plus) {
    if (tree[v].op == '+') {
        traverse(tree[v].left, positive, tree, plus);
        traverse(tree[v].right, positive, tree, plus);
    }
    else if (tree[v].op == '-') {
        traverse(tree[v].left, positive, tree, plus);
        traverse(tree[v].right, !positive, tree, plus);
    }
    else {
        plus[v] = positive;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Node> tree(2 * n, Node(0, -1, -1));
    vector<ll> values(n + 1);
    vector<bool> plus(n + 1, false);

    for (int i = 1; i <= n; i++) {
        cin >> values[i];
    }

    sort(values.begin() + 1, values.end());

    for (int i = n + 1; i < 2 * n; i++) {
        char op;
        int left, right;
        cin >> op >> left >> right;

        tree[i] = Node(op, left, right);
    }

    traverse(2 * n - 1, true, tree, plus);

    int negatives = 0;

    for (int i = 1; i <= n; i++) {
        if (!plus[i]) negatives++;
    }

    ll ans = 0;

    for (int i = 1; i <= n; i++) {
        if (i <= negatives) ans -= values[i];
        else ans += values[i];
    }

    cout << ans;
}
