// BOJ 24505 - blobhyperthink
// 난이도: Platinum IV
// 푼 날짜: 2026-12-15
// https://www.acmicpc.net/problem/24505

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

constexpr ll mod = 1e9 + 7;

struct Value {
    array<ll, 11> inner { {} };

    Value() {}
    Value(array<ll, 11> &v): inner(v) {}

    Value operator+(Value &other) {
        Value new_value;

        for (int i = 0; i < 11; i++) {
            new_value.inner[i] = (this->inner[i] + other.inner[i]) % mod;
        }

        return new_value;
    }
};

vector<Value> segtree;

void update(int x, Value &value, int left, int right, int index) {
    if (left == right) {
        segtree[index] = segtree[index] + value;
        return;
    }

    int mid = (left + right) / 2;
    
    if (x <= mid) {
        update(x, value, left, mid, 2 * index);
    }
    else {
        update(x, value, mid + 1, right, 2 * index + 1);
    }

    segtree[index] = segtree[2 * index] + segtree[2 * index + 1];
}

Value query(int a, int b, int left, int right, int index) {
    if (a > b) return Value();

    if (left > b || right < a) return Value();

    if (left >= a && right <= b) {
        return segtree[index];
    }

    int mid = (left + right) / 2;
    Value lv = query(a, b, left, mid, 2 * index);
    Value rv = query(a, b, mid + 1, right, 2 * index + 1);
    return lv + rv;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n < 11) {
        cout << 0;
        return 0;
    }

    segtree = vector<Value>(4 * (n + 1));

    for (int i = 0; i < n; i++) {
        ll a;
        cin >> a;

        // cerr << format("Performing query 1, {}\n", a - 1);

        Value prev = query(1, a - 1, 1, n, 1);

        for (int i = 10; i > 0; i--) {
            prev.inner[i] = prev.inner[i - 1];
        }

        prev.inner[0] = 1;
        
        // cerr << "\tResult:\n";
        // for (auto &arr: prev.inner) {
        //     cerr << arr << " ";
        // }
        // cerr << "\n";

        update(a, prev, 1, n, 1);
    }

    ll final_value = 0;
    for (int i = 1; i <= n; i++) {
        Value v = query(i, i, 1, n, 1);

        // for (auto &arr: v.inner) {
        //     cerr << arr << " ";
        // }
        // cerr << "\n";

        final_value += v.inner[10];
        final_value %= mod;
    }

    cout << final_value;

    return 0;
}
