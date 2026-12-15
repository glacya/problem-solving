// BOJ 9345 - 디지털 비디오 디스크(DVDs)
// 난이도: Platinum III
// 푼 날짜: 2026-12-15
// https://www.acmicpc.net/problem/9345

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

struct Node {
    ll min_disk = 1e9;
    ll max_disk = -1;

    Node() {}
    Node(ll id, ll xd): min_disk(id), max_disk(xd) {}

    Node operator+(Node &other) {
        return Node(min(this->min_disk, other.min_disk), max(this->max_disk, other.max_disk));
    }
};

vector<Node> segtree;

void construct(int n) {
    int v = 1;

    while (v < n) {
        v <<= 1;
    }

    segtree = vector<Node>(2 * v);
    // cerr << "Constructed segment tree with " << 2 * v << " elements\n";

    for (int i = 0; i < n; i++) {
        // cerr << format("segtree[{}] = {}\n", v + i, i);
        segtree[v + i] = Node(i, i);
    }

    while (v > 1) {
        v >>= 1;

        for (int i = 0; i < v; i++) {
            int index = v + i;
            segtree[index] = segtree[index * 2] + segtree[index * 2 + 1];
            
            // cerr << format("segtree[{}] = {} {} {}\n", index, segtree[index].min_disk, segtree[index].max_disk, segtree[index].disk_sum);
        }
    }
}

void update(int x, ll value, int left, int right, int index) {
    if (left == right) {
        segtree[index] = Node(value, value);
        return;
    }

    int mid = (left + right) / 2;

    if (x <= mid) update(x, value, left, mid, 2 * index);
    else update(x, value, mid + 1, right, 2 * index + 1);

    segtree[index] = segtree[2 * index] + segtree[2 * index + 1];
}

Node query(int a, int b, int left, int right, int index) {
    if (a > b) return Node();
    if (a > right || b < left) return Node();

    // cerr << format("\tquery({}, {}, {}, {}, {})\n", a, b, left, right, index);

    if (left >= a && right <= b) {
        return segtree[index];
    } 
        

    int mid = (left + right) / 2;
    Node lv = query(a, b, left, mid, 2 * index);
    Node rv = query(a, b, mid + 1, right, 2 * index + 1);
    return lv + rv;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        cin >> n >> k;

        construct(n);
        int v = segtree.size() / 2;

        for (int q = 0; q < k; q++) {
            int qr, a, b;
            cin >> qr >> a >> b;

            if (qr == 0) {
                // cerr << format("Update({}, {})\n", a, b);

                Node av = query(a, a, 0, v - 1, 1);
                Node bv = query(b, b, 0, v - 1, 1);
                update(a, bv.max_disk, 0, v - 1, 1);
                update(b, av.max_disk, 0, v - 1, 1);
            }
            else {
                Node result = query(a, b, 0, v - 1, 1);

                // cerr << format("Query({}, {}): {} {} {}\n", a, b, result.min_disk, result.max_disk, result.disk_sum);

                if (result.min_disk == a 
                    && result.max_disk == b) 
                {
                    cout << "YES\n";
                }
                else {
                    cout << "NO\n";
                }
            }
        }
    }

    return 0;
}
