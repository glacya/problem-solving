// BOJ 1395 - 스위치
// 난이도: Platinum III
// 푼 날짜: 2026-12-31
// https://www.acmicpc.net/problem/1395

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

struct Node {
    int value = 0;
    int length = 0;
    bool lazy = false;

    Node() {}
    Node(int value, int length, bool lazy): value(value), length(length), lazy(lazy) {}
};

vector<Node> segtree;

void construct(int n, int seg_size) {
    for (int i = 0; i < n; i++) {
        segtree[seg_size / 2 + i] = Node(0, 1, false);
    }

    for (int index = seg_size / 2 - 1; index >= 1; index--) {
        Node &left = segtree[2 * index];
        Node &right = segtree[2 * index + 1];

        segtree[index] = Node(left.value + right.value, left.length + right.length, false);
    }
}

void propagate(int index) {
    // Resolve laziness.
    Node &current = segtree[index];

    if (current.lazy) {

        // cerr << format("\tResolving node at index {}\n", index);
        current.lazy = false;
        current.value = current.length - current.value;

        int segtree_size = segtree.size();

        // Propagate.
        if (index < segtree_size / 2) {
            // cerr << format("\tPropagate to {}, {}\n", 2 * index, 2 * index + 1);
            segtree[2 * index].lazy = !segtree[2 * index].lazy;
            segtree[2 * index + 1].lazy = !segtree[2 * index + 1].lazy;
        }
    }
}

void update(int a, int b, int l, int r, int index) {
    propagate(index);

    if (a > r || b < l) return;

    // cerr << format("update({}, {}, {}, {}, {})\n", a, b, l, r, index);

    if (l >= a && r <= b) {
        segtree[index].lazy = !segtree[index].lazy;
        propagate(index);
        // cerr << format("\tSet node {} value to {}\n", index, segtree[index].value);
        // cerr << format("\tFlipping laziness value of node at index {} to {}\n", index, segtree[index].lazy);
        return;
    }

    int mid = (l + r) / 2;
    
    update(a, b, l, mid, 2 * index);
    update(a, b, mid + 1, r, 2 * index + 1);

    segtree[index].value = segtree[2 * index].value + segtree[2 * index + 1].value;

    // cerr << format("\tSet node {} value to {}\n", index, segtree[index].value);
}

int query(int a, int b, int l, int r, int index) {
    propagate(index);

    if (a > r || b < l) return 0;

    // cerr << format("query({}, {}, {}, {}, {})\n", a, b, l, r, index);

    if (l >= a && r <= b) {
        // cerr << format("\tReturned {}\n", segtree[index].value);
        return segtree[index].value;
    }

    int mid = (l + r) / 2;

    int lv = query(a, b, l, mid, 2 * index);
    int rv = query(a, b, mid + 1, r, 2 * index + 1);

    return lv + rv;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int segtree_size = 1;
    while (segtree_size < n) {
        segtree_size <<= 1;
    }

    segtree_size <<= 1;

    segtree = vector<Node>(segtree_size + 1);
    construct(n, segtree_size);
    
    for (int i = 0; i < m; i++) {
        int o, s, t;
        cin >> o >> s >> t;

        if (o == 0) {
            update(s, t, 1, segtree_size / 2, 1);
        }
        else {
            cout << query(s, t, 1, segtree_size / 2, 1) << "\n";
        }
    }

    return 0;
}
