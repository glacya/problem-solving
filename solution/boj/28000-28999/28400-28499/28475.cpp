// BOJ 28475 - 편광판
// 난이도: Platinum V
// 푼 날짜: 2023-09-24
// https://www.acmicpc.net/problem/28475

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<bool> segtree;
vector<int> arr;

bool query(int a, int b, int l, int r, int index) {
    if (l > b || r < a) return false;
    
    if (l >= a && r <= b) return segtree[index];
    
    int mid = (l + r) / 2;
    return query(a, b, l, mid, 2 * index) || query(a, b, mid + 1, r, 2 * index + 1);
}

void update(int x, bool v, int l, int r, int index) {
    if (x < l || x > r) return;
    
    if (l == r) {
        segtree[index] = v;
        return;
    }
    
    int mid = (l + r) / 2;
    if (x <= mid) update(x, v, l, mid, 2 * index);
    else update(x, v, mid + 1, r, 2 * index + 1);
    
    segtree[index] = segtree[2 * index] || segtree[2 * index + 1];
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    segtree = vector<bool>(4 * n);
    arr = vector<int>(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        
        if (i > 1) {
            int mod = (arr[i] - arr[i - 1] + 8) % 8;
            bool val = (mod == 2 || mod == 6);
            
            update(i - 1, val, 1, n - 1, 1);
        }
    }
    
    while (m--) {
        int q;
        cin >> q;
        
        if (q == 1) {
            int a, b;
            cin >> a >> b;
            
            arr[a] = b;
            if (a > 1) {
                int mod = (arr[a] - arr[a - 1] + 8) % 8;
                update(a - 1, mod == 2 || mod == 6, 1, n - 1, 1);
            }
            
            if (a < n) {
                int mod = (arr[a + 1] - arr[a] + 8) % 8;
                update(a, mod == 2 || mod == 6, 1, n - 1, 1);
            }
        }
        else {
            int a, b;
            cin >> a >> b;
            
            if (query(a, b - 1, 1, n - 1, 1)) {
                cout << "0\n";
            }
            else {
                cout << "1\n";
            }
        }
    }
}
