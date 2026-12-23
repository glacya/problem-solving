// BOJ 30207 - 식당지원 차출
// 난이도: Platinum IV
// 푼 날짜: 2023-10-08
// https://www.acmicpc.net/problem/30207

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

constexpr ll mod = 1e9 + 7;

int qtype = 1;
ll base;
ll period;

class Node {
public:
    ll num;
    ll count;
    
    Node() {}
    Node(ll n, ll c) {
        this->num = n;
        this->count = c;
    }
    
    bool operator<(const Node &n) const {
        if (this->count == n.count) return this->num > n.num;
        return this->count > n.count;
    }
};

class Query {
    public:
    ll t;
    ll num;
    ll index;
    ll result = -1;
    
    Query() {}
    Query(ll t, ll n, ll i) {
        this->t = t;
        this->num = n;
        this->index = i;
    }
    
    bool operator<(const Query &q) const {
        if (qtype == 0) return this->index < q.index;
        else if (qtype == 1) return this->t < q.t;
        else return (this->t - base) % period < (q.t - base) % period;
    }
};

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    ll maxv = 0;
    ll timer = 0;
    
    priority_queue<Node> pq;
    vector<ll> count(n + 1);
    vector<ll> added(n + 1);
    
    ll total = 0;
    for (int i = 1; i <= n; i++) {
        cin >> count[i];
        maxv = max(maxv, count[i]);
        total += count[i];
        pq.push(Node(i, count[i]));
    }
    
    ll q;
    cin >> q;

    vector<Query> queries(q);
    for (ll i = 0; i < q; i++) {
        ll t, num;
        cin >> t >> num;
        
        queries[i] = Query(t, num, i);
    }
    
    if (n == 3) {
        for (ll i = 0; i < q; i++) {
            cout << queries[i].t << "\n";
        }
        return 0;
    }
    
    qtype = 1;
    sort(queries.begin(), queries.end());
    
    ll qid = 0;
    while (pq.top().count < maxv) {
        if (n % 3 == 0 && total % 3 && pq.top().count + 1 == maxv) {
            break;
        }
        
        vector<Node> sol(3);
        for (int i = 0; i < 3; i++) {
            sol[i] = pq.top();
            pq.pop();
        }
        for (int i = 0; i < 3; i++) {
            sol[i].count += 1;
            pq.push(sol[i]);
            added[sol[i].num]++;
            
            maxv = max(sol[i].count, maxv);
        }
        total += 3;
        timer++;
        
        while (qid < q && queries[qid].t == timer) {
            queries[qid].result = added[queries[qid].num];
            qid++;
        }
        
        if (qid == q) break;
    }
    
    period = (n % 3) ? n : (n / 3);
    base = timer;
    
    qtype = 2;
    if (qid < q)
        sort(queries.begin() + qid, queries.end());
    
    vector<ll> rep_inc(n + 1);
    
    ll period_inc = (n % 3) ? 3 : 1;
    
    for (ll i = 0; i < period; i++) {
        while (qid < q && (queries[qid].t - base) % period == i) {
            queries[qid].result = added[queries[qid].num] +
                rep_inc[queries[qid].num] + (queries[qid].t - base) / period * period_inc;
            qid++;
        }
        
        if (qid == q) break;
        
        vector<Node> sol(3);
        for (int i = 0; i < 3; i++) {
            sol[i] = pq.top();
            pq.pop();
        }
        for (int i = 0; i < 3; i++) {
            sol[i].count += 1;
            pq.push(sol[i]);
            rep_inc[sol[i].num]++;
        }
    }
    
    qtype = 0;
    sort(queries.begin(), queries.end());
    
    for (auto z: queries) {
        cout << z.result << "\n";
    }
    
    return 0;
}
