// BOJ 13544 - 수열과 쿼리 3
// 난이도: Platinum III
// 푼 날짜: 2023-08-28
// https://www.acmicpc.net/problem/13544

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

vector<vector<int>> mergetree;

int query(int a, int b, int k, int l, int r, int index) {
    if (a <= l && b >= r) {
        vector<int> &tree_now = mergetree[index];
        auto it = lower_bound(tree_now.begin(), tree_now.end(), k + 1);
        int dist = distance(it, tree_now.end());
        
        return dist;
    }
    
    if (a > r || b < l) {
        return 0;
    }
    
    int mid = (l + r) / 2;
    return query(a, b, k, l, mid, 2 * index) + query(a, b, k, mid + 1, r, 2 * index + 1);
}

void update(int i, int v, int l, int r, int index) {
    if (l == r) {
        mergetree[index] = {v};
        return;
    }
    
    int mid = (l + r) / 2;
    
    if (i <= mid) update(i, v, l, mid, 2 * index);
    else update(i, v, mid + 1, r, 2 * index + 1);
}

void merge_step(int l, int r, int index) {
    if (l == r) return;
    
    int mid = (l + r) / 2;
    
    merge_step(l, mid, 2 * index);
    merge_step(mid + 1, r, 2 * index + 1);
    
    vector<int> &left = mergetree[2 * index];
    vector<int> &right = mergetree[2 * index + 1];
    
    vector<int> next(left.size() + right.size());
    merge(left.begin(), left.end(), right.begin(), right.end(), next.begin());
    
    mergetree[index] = next;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    mergetree = vector<vector<int>>(4 * (n + 1));
    
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        update(i, x, 1, n, 1);
    }
    
    merge_step(1, n, 1);
    
    int m;
    cin >> m;
    
    int prev = 0;
    while (m--) {
        int a, b, c;
        cin >> a >> b >> c;
        
        int i = a ^ prev;
        int j = b ^ prev;
        int k = c ^ prev;
        
        int ans = query(i, j, k, 1, n, 1);
        prev = ans;
        cout << ans << "\n";
    }
    
    return 0;
}
