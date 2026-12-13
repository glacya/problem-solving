// BOJ 12844 - XOR
// 난이도: Platinum III
// 푼 날짜: 2023-09-05
// https://www.acmicpc.net/problem/12844

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

class Node {
public:
    int value;
    int lazy;
    
    Node() {}
    Node(int v, int l) {
        this->value = v;
        this->lazy = l;
    }
};

vector<Node> segtree;
vector<int> arr;

void construct(int l, int r, int index) {
    if (l == r) {
        segtree[index].value = arr[l];
        return;
    }
    
    int mid = (l + r) / 2;
    construct(l, mid, 2 * index);
    construct(mid + 1, r, 2 * index + 1);
    
    int lv = segtree[2 * index].value;
    int rv = segtree[2 * index + 1].value;
    segtree[index].value = lv ^ rv;
}

int query(int a, int b, int l, int r, int index) {
    int lazy = segtree[index].lazy;
    
    if (lazy) {
        if ((r - l + 1) % 2) {
            segtree[index].value ^= lazy;
        }
        
        if (l != r) {
            segtree[2 * index].lazy ^= lazy;
            segtree[2 * index + 1].lazy ^= lazy;
        }
        segtree[index].lazy = 0;
    }
    
    if (a <= l && b >= r) {
        return segtree[index].value;
    }
    
    if (a > r || b < l) {
        return 0;
    }
    
    int mid = (l + r) / 2;
    int lv = query(a, b, l, mid, 2 * index);
    int rv = query(a, b, mid + 1, r, 2 * index + 1);
    return lv ^ rv;
}

void update(int a, int b, int v, int l, int r, int index) {
    int lazy = segtree[index].lazy;
    
    if (lazy) {
        if ((r - l + 1) % 2) {
            segtree[index].value ^= lazy;
        }
        
        if (l != r) {
            segtree[2 * index].lazy ^= lazy;
            segtree[2 * index + 1].lazy ^= lazy;
        }
        
        segtree[index].lazy = 0;
    }
    
    if (a <= l && b >= r) {
        if ((r - l + 1) % 2) {
            segtree[index].value ^= v;
        }
        
        if (l != r) {
            segtree[2 * index].lazy ^= v;
            segtree[2 * index + 1].lazy ^= v;
        }
        
        return;
    }
    
    if (a > r || b < l) {
        return;
    }
    
    int mid = (l + r) / 2;
    
    update(a, b, v, l, mid, 2 * index);
    update(a, b, v, mid + 1, r, 2 * index + 1);
    
    segtree[index].value = segtree[2 * index].value ^ segtree[2 * index + 1].value;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    segtree = vector<Node>(4 * n);
    arr = vector<int>(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    construct(0, n - 1, 1);
    
    int m;
    cin >> m;
    
    while (m--) {
        int q;
        cin >> q;
        
        if (q == 1) {
            int i, j, k;
            cin >> i >> j >> k;
            
            update(i, j, k, 0, n - 1, 1);
        }
        else {
            int i, j;
            cin >> i >> j;
            
            cout << query(i, j, 0, n - 1, 1) << "\n";
        }
    }
}
