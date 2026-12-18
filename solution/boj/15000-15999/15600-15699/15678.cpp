// BOJ 15678 - 연세워터파크
// 난이도: Platinum V
// 푼 날짜: 2023-12-16
// https://www.acmicpc.net/problem/15678

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

vector<ll> segtree;

void update(int x, ll v, int l, int r, int index) {
    if (l == r) {
        segtree[index] = v;
        return;
    }
    
    int mid = (l + r) / 2;
    
    if (x <= mid) update(x, v, l, mid, 2 * index);
    else update(x, v, mid + 1, r, 2 * index + 1);
    
    segtree[index] = max(segtree[2 * index], segtree[2 * index + 1]);
}

ll query(int a, int b, int l, int r, int index) {
    if (a > b) return 0;
    if (l > b || a > r) return -1e18;
    
    if (l >= a && r <= b) return segtree[index];
    
    int mid = (l + r) / 2;
    
    return max(query(a, b, l, mid, 2 * index), query(a, b, mid + 1, r, 2 * index + 1));
}

int main() {
    fastio;
    
    int n, d;
    cin >> n >> d;
    
    vector<ll> arr(n);
    
    for (int i = 0; i < n; i++)
        cin >> arr[i];
    
    segtree = vector<ll>(4 * n, -1e18);
    
    ll max_score = -1e18;
    for (int i = 0; i < n; i++) {
        ll min_prev = max(0ll, query(max(i - d, 0), i - 1, 0, n - 1, 1));
        
        // cout << "Step " << i << ": querying " << max(i - d, 0) << " from " << i - 1 << ": " << min_prev + arr[i] << "\n";
        
        update(i, min_prev + arr[i], 0, n - 1, 1);
        max_score = max(max_score, min_prev + arr[i]);
    }
    
    cout << max_score;
}
