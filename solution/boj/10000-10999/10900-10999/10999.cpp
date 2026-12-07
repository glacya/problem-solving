// BOJ 10999 - 구간 합 구하기 2
// 난이도: Platinum IV
// 푼 날짜: 2023-04-21
// https://www.acmicpc.net/problem/10999

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

class Node {
    public:
    ll value;
    ll lazy;
    
    Node() {
        this->value = 0;
        this->lazy = 0;
    }
    
    Node(ll v) {
        this->value = v;
        this->lazy = 0;
    }
};

vector<Node> segtree;
vector<ll> sequence;

void initialize(ll node, ll left, ll right) {
    if (left == right) {
        segtree[node] = Node(sequence[left]);
        return;
    }
    
    initialize(node * 2, left, (left + right) / 2);
    initialize(node * 2 + 1, (left + right) / 2 + 1, right);
    
    segtree[node] = Node(segtree[node * 2].value + segtree[node * 2 + 1].value);
}

// Update the values in [a, b] by value.
void update(ll node, ll left, ll right, ll a, ll b, ll value) {
    // If the node has lazy value to propagate, propagate to children.
    if (segtree[node].lazy != 0) {
        segtree[node].value += segtree[node].lazy * (right - left + 1);
        if (left != right) {
            segtree[node * 2].lazy += segtree[node].lazy;
            segtree[node * 2 + 1].lazy += segtree[node].lazy;
        }
        segtree[node].lazy = 0;
    }
    
    // If there is no intersection between [a, b] and [left, right], just return.
    if (a > right || b < left) return;
    
    // Ok, found the correct interval. Add value and propagate it to the children nodes.
    if (a <= left && b >= right) {
        segtree[node].value += value * (right - left + 1);
        if (left != right) {
            segtree[node * 2].lazy += value;
            segtree[node * 2 + 1].lazy += value;
        }
        return;
    }
    
    // Not a matching interval. Update the children nodes.
    update(node * 2, left, (left + right) / 2, a, b, value);
    update(node * 2 + 1, (left + right) / 2 + 1, right, a, b, value);
    
    // Retrieve correct values from the children nodes.
    segtree[node].value = segtree[node * 2].value + segtree[node * 2 + 1].value;
}

// Find the answer about (a, b) from the interval [left, right]
ll query(ll node, ll left, ll right, ll a, ll b) {
    // Propagate lazy value to children nodes.
    if (segtree[node].lazy != 0) {
        segtree[node].value += segtree[node].lazy * (right - left + 1);
        if (left != right) {
            segtree[node * 2].lazy += segtree[node].lazy;
            segtree[node * 2 + 1].lazy += segtree[node].lazy;
        }
        segtree[node].lazy = 0;
    }
    
    if (a > right || b < left) return 0;
    if (a <= left && b >= right) return segtree[node].value;
    
    return query(node * 2, left, (left + right) / 2, a, b) + query(node * 2 + 1, (left + right) / 2 + 1, right, a, b);
}


int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    
    int N, M, K;
    cin >> N >> M >> K;
    
    segtree = vector<Node>(4 * N);
    sequence = vector<ll>(N + 1);
    
    for (int i = 1; i <= N; i++) {
        cin >> sequence[i];
    }
    
    initialize(1, 1, N);
    
    for (int i = 0; i < M + K; i++) {
        ll kind;
        cin >> kind;
        
        if (kind == 1) {
            ll b, c, d;
            cin >> b >> c >> d;
            update(1, 1, N, b, c, d);
        }
        else {
            ll b, c;
            cin >> b >> c;
            cout << query(1, 1, N, b, c) << "\n";
        }
    }
    
}
