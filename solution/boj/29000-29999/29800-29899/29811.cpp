// BOJ 29811 - 지각하기 싫어
// 난이도: Gold IV
// 푼 날짜: 2023-09-15
// https://www.acmicpc.net/problem/29811

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9;

vector<pair<int, int>> stree1;
vector<pair<int, int>> stree2;

void update(vector<pair<int, int>> &segtree, int x, int v, int l, int r, int index) {
    if (l == r) {
        segtree[index] = make_pair(l, v);
        return;
    }
    
    int mid = (l + r) / 2;
    if (x <= mid) {
        update(segtree, x, v, l, mid, 2 * index);
    }
    else {
        update(segtree, x, v, mid + 1, r, 2 * index + 1);
    }
    
    auto pl = segtree[2 * index];
    auto pr = segtree[2 * index + 1];
    
    if (pl.second > pr.second) {
        segtree[index] = pr;
    }
    else {
        segtree[index] = pl;
    }
}

int main() {
    fastio;
    int n, m;
    cin >> n >> m;
    
    stree1 = vector<pair<int, int>>(4 * n);
    stree2 = vector<pair<int, int>>(4 * m);
    
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        update(stree1, i, x, 1, n, 1);
    }
    
    for (int i = 1; i <= m; i++) {
        int x;
        cin >> x;
        update(stree2, i, x, 1, m, 1);
    }
    
    int k;
    cin >> k;
    
    while (k--) {
        char q;
        cin >> q;
        
        if (q == 'U') {
            int x, y;
            cin >> x >> y;
            
            if (x > n) {
                update(stree2, x - n, y, 1, m, 1);
            }
            else {
                update(stree1, x, y, 1, n, 1);
            }
        }
        else {
            cout << stree1[1].first << " " << stree2[1].first + n << "\n";
        }
    }
}
