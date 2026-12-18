// BOJ 16978 - 수열과 쿼리 22
// 난이도: Platinum IV
// 푼 날짜: 2023-08-28
// https://www.acmicpc.net/problem/16978

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

class Query {
public:
    int seq;
    int k;
    int i;
    int j;
    ll ans;
    
    Query() {}
    Query(int s, int k, int i, int j) {
        this->seq = s;
        this->k = k;
        this->i = i;
        this->j = j;
    }
};

bool cmp(const Query &q1, const Query &q2) {
    return q1.k < q2.k;
}

vector<ll> segtree;

ll update(int i, ll v, int l, int r, int index) {
    if (l == r) {
        ll prev = segtree[index];
        segtree[index] = v;
        return v - prev;
    }
    
    int mid = (l + r) / 2;
    
    ll delta = 0;
    if (i <= mid) {
        delta = update(i, v, l, mid, 2 * index);
    }
    else {
        delta = update(i, v, mid + 1, r, 2 * index + 1);
    }
    
    segtree[index] += delta;
    return delta;
}

ll query(int a, int b, int l, int r, int index) {
    if (a <= l && b >= r) {
        return segtree[index];
    }
    
    if (a > r || b < l) {
        return 0;
    }
    
    int mid = (l + r) / 2;
    
    return query(a, b, l, mid, 2 * index) + query(a, b, mid + 1, r, 2 * index + 1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    segtree = vector<ll>(4 * (n + 1));
    
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        update(i, x, 1, n, 1);
    }
    
    vector<pair<int, ll>> query1;
    vector<Query> query2;
    
    int m;
    cin >> m;
    
    int query_seq = 0;
    
    while (m--) {
        int q;
        cin >> q;
        
        if (q == 1) {
            int i;
            ll v;
            cin >> i >> v;
            
            query1.push_back(make_pair(i, v));
        }
        else {
            int k, i, j;
            cin >> k >> i >> j;
            query2.push_back(Query(query_seq++, k, i, j));
        }
    }
    
    sort(query2.begin(), query2.end(), cmp);
    
    vector<ll> q2ans(query2.size());
    
    int q2x = 0;
    for (int i = 0; i <= query1.size(); i++) {
        auto &q = query1[i];
        
        while (q2x < query2.size() && query2[q2x].k == i) {
            q2ans[query2[q2x].seq] = query(query2[q2x].i, query2[q2x].j, 1, n, 1);
            q2x++;
        }
        
        if (q2x == query2.size()) {
            break;
        }
        
        if (i == query1.size()) break;
        
        update(q.first, q.second, 1, n, 1);
    }
    
    for (int i = 0; i < q2ans.size(); i++) {
        cout << q2ans[i] << "\n";
    }
    
    return 0;
}
