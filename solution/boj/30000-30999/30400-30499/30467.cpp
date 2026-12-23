// BOJ 30467 - 등불 날리기
// 난이도: Platinum IV
// 푼 날짜: 2023-11-06
// https://www.acmicpc.net/problem/30467

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<ll> segtree;

void update(int at, ll v, int l, int r, int index) {
    if (l == r) {
        segtree[index] += v;
        return;
    }
    
    int mid = (l + r) / 2;
    
    if (at <= mid) {
        update(at, v, l, mid, 2 * index);
    }
    else {
        update(at, v, mid + 1, r, 2 * index + 1);
    }
    
    segtree[index] = segtree[2 * index] + segtree[2 * index + 1];
}

ll query(int a, int b, int l, int r, int index) {
    if (a > b) return 0;
    
    if (l >= a && r <= b) {
        return segtree[index];
    }
    
    if (l > b || r < a) {
        return 0;
    }
    
    int mid = (l + r) / 2;
    
    return query(a, b, l, mid, 2 * index) + query(a, b, mid + 1, r, 2 * index + 1);
}

int main() {
    fastio;
    
    int n, s;
    cin >> n >> s;
    
    segtree = vector<ll>(4 * (n + 1));
    
    ll global_max = 0;
    ll current_pray = 0;
    
    vector<pair<int, int>> arr(n);
    auto s1 = [](const pair<int, int> &p1, const pair<int, int> &p2) -> bool { return p1.first < p2.first; };
    auto s2 = [](const pair<int, int> &p1, const pair<int, int> &p2) -> bool { return p1.second < p2.second; };
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        arr[i] = {x, i};
    }
    
    sort(arr.begin(), arr.end(), s1);
    
    int last = -1e9;
    int v = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i].first == last) {
            arr[i].first = v;
        }
        else {
            last = arr[i].first;
            arr[i].first = ++v;
        }
    }
    
    sort(arr.begin(), arr.end(), s2);
    
    // for (int i = 0; i < n; i++) {
    //     cout << arr[i].first << ", " << arr[i].second << "\n";
    // }
    
    for (int i = 0; i < n; i++) {
        int x = arr[i].first;
        
        if (i >= s) {
            current_pray -= query(arr[i - s].first + 1, n, 1, n, 1);
            update(arr[i - s].first, -1, 1, n, 1);
        }
        
        update(x, 1, 1, n, 1);
        current_pray += query(1, x - 1, 1, n, 1);
        global_max = max(global_max, current_pray);
    }
    
    cout << global_max;
}
