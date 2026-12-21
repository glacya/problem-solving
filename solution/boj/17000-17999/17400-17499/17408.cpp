// BOJ 17408 - 수열과 쿼리 24
// 난이도: Platinum IV
// 푼 날짜: 2023-08-28
// https://www.acmicpc.net/problem/17408

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

vector<pair<int, int>> segtree;

pair<int, int> update(int i, int v, int l, int r, int index) {
    pair<int, int> p = segtree[index];
    if (l == r) {
        segtree[index] = make_pair(0, v);
        return segtree[index];
    }
    
    int mid = (l + r) / 2;
    
    pair<int, int> p1;
    pair<int, int> p2;
    if (i <= mid) {
        p1 = update(i, v, l, mid, 2 * index);
        p2 = segtree[2 * index + 1];
    }
    else {
        p1 = update(i, v, mid + 1, r, 2 * index + 1);
        p2 = segtree[2 * index];
    }
    
    if (p1.second < p2.second) {
        segtree[index] = make_pair(max(p1.second, p2.first), p2.second);
    }
    else {
        segtree[index] = make_pair(max(p1.first, p2.second), p1.second);
    }
    
    return segtree[index];
}

pair<int, int> query(int a, int b, int l, int r, int index) {
    if (a <= l && b >= r) {
        return segtree[index];
    }
    
    if (a > r || b < l) {
        return make_pair(0, 0);
    }
    
    int mid = (l + r) / 2;
    pair<int, int> lp = query(a, b, l, mid, 2 * index);
    pair<int, int> rp = query(a, b, mid + 1, r, 2 * index + 1);
    
    if (lp.second > rp.second) {
        return make_pair(max(lp.first, rp.second), lp.second);
    }
    else {
        return make_pair(max(lp.second, rp.first), rp.second);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    segtree = vector<pair<int, int>>(4 * (n + 1));
    
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        update(i, x, 1, n, 1);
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
            int l, r;
            cin >> l >> r;
            
            pair<int, int> ans = query(l, r, 1, n, 1);
            cout << ans.first + ans.second << "\n";
        }
    }
    
    return 0;
}
