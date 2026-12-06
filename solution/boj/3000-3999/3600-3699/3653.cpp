// BOJ 3653 - 영화 수집
// 난이도: Platinum IV
// 푼 날짜: 2023-09-21
// https://www.acmicpc.net/problem/3653

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<int> segtree;
vector<int> pos;

void update(int x, int v, int l, int r, int index) {
    if (l == r) {
        segtree[index] = v;
        return;
    }
    
    int mid = (l + r) / 2;
    if (x <= mid) update(x, v, l, mid, 2 * index);
    else update(x, v, mid + 1, r, 2 * index + 1);
    
    segtree[index] = segtree[2 * index] + segtree[2 * index + 1];
}

int query(int a, int b, int l, int r, int index) {
    if (l > b || r < a) return 0;
    if (l >= a && r <= b) return segtree[index];
    
    int mid = (l + r) / 2;
    return query(a, b, l, mid, 2 * index) + query(a, b, mid + 1, r, 2 * index + 1);
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        
        segtree = vector<int>(4 * (n + m + 1));
        pos = vector<int>(n + 1);
        int next_pos = m;
        
        for (int i = m + 1; i <= m + n; i++) {
            update(i, 1, 1, m + n, 1);
            pos[i - m] = i;
        }
        
        for (int i = 0; i < m; i++) {
            int movie;
            cin >> movie;
            
            int movie_pos = pos[movie];
            cout << query(1, movie_pos - 1, 1, m + n, 1) << " ";
            update(next_pos, 1, 1, m + n, 1);
            update(movie_pos, 0, 1, m + n, 1);
            
            pos[movie] = next_pos;
            next_pos--;
        }
        cout << "\n";
    }
    
    
    return 0;
}
