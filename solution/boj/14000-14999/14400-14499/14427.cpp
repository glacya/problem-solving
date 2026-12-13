// BOJ 14427 - 수열과 쿼리 15
// 난이도: Gold III
// 푼 날짜: 2023-08-27
// https://www.acmicpc.net/problem/14427

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

class Node {
  public:
    int value;
    int index;
    
    Node() {}
    Node(int i, int v) {
        this->value = v;
        this->index = i;
    }
};

vector<Node> segtree;
vector<int> arr;

void update(int i, int v, int l, int r, int index) {
    if (l == r) {
        segtree[index] = Node(i, v);
        return;
    }
    
    int mid = (l + r) / 2;
    
    if (i <= mid) {
        update(i, v, l, mid, 2 * index);
    }
    else {
        update(i, v, mid + 1, r, 2 * index + 1);
    }
    
    Node left = segtree[2 * index];
    Node right = segtree[2 * index + 1];
    
    if (left.value <= right.value) {
        segtree[index] = left;
    }
    else {
        segtree[index] = right;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    segtree = vector<Node>(4 * (n + 1));
    arr = vector<int>(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        update(i, arr[i], 1, n, 1);
    }
    
    int m;
    cin >> m;
    
    while (m--) {
        int q;
        cin >> q;
        
        if (q == 1) {
            int i, v;
            cin >> i >> v;
            
            update(i, v, 1, n, 1);
        }
        else {
            cout << segtree[1].index << "\n";
        }
    }
    
    return 0;
}
