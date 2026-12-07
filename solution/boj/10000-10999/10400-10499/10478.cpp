// BOJ 10478 - 단위
// 난이도: Gold IV
// 푼 날짜: 2023-07-03
// https://www.acmicpc.net/problem/10478

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;
typedef long long ll;

ll gcd(ll a, ll b) {
    if (a == b) return a;
    
    ll c = max(a, b);
    ll d = min(a, b);
    
    if (d == 0) return c;
    
    return gcd(d, c % d);
}

class Fraction {
    public:
    ll p = 0;
    ll q = 0;
    
    Fraction() {}
    Fraction(ll p, ll q) {
        ll g = gcd(p, q);
        
        this->p = p / g;
        this->q = q / g;
    }
    
    bool nonzero() {
        return !(this->p == 0 && this->q == 0);
    }
};

bool comp(pair<ll, string> &p1, pair<ll, string> &p2) {
    return p1.first < p2.first;
}

int find_metric(vector<string> &metrics, string &s) {
    for (int i = 0; i < (int) metrics.size(); i++) {
        if (metrics[i] == s) return i;
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    while (1) {
        int n;
        cin >> n;
        
        if (n == 0) break;
        
        vector<string> metrics(n);
        for (int i = 0; i < n; i++) {
            cin >> metrics[i];
        }
        
        vector<vector<Fraction>> edges(n, vector<Fraction>(n));
        
        for (int i = 1; i < n; i++) {
            string m1, eq, m2;
            ll factor;
            
            cin >> m1 >> eq >> factor >> m2;
            
            int i1 = find_metric(metrics, m1);
            int i2 = find_metric(metrics, m2);
            
            edges[i1][i2] = Fraction(factor, 1);
            edges[i2][i1] = Fraction(1, factor);
        }
        
        vector<bool> visited(n);
        vector<Fraction> dist(n);
        queue<int> q;
        q.push(0);
        dist[0] = Fraction(1, 1);
        
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            
            visited[x] = true;
            
            for (int i = 0; i < n; i++) {
                Fraction &d = edges[x][i];
                if (d.nonzero() && !visited[i]) {
                    dist[i] = Fraction(dist[x].p * d.p, dist[x].q * d.q);
                    q.push(i);
                }
            }
        }
        
        Fraction min_frac(1, 1);
        for (int i = 0; i < n; i++) {
            if (min_frac.p * dist[i].q > min_frac.q * dist[i].p) {
                min_frac = dist[i];
            }
        }
        
        vector<pair<ll, string>> metric_order;
        for (int i = 0; i < n; i++) {
            dist[i] = Fraction(dist[i].p * min_frac.q, dist[i].q * min_frac.p);
            metric_order.push_back(make_pair(dist[i].p, metrics[i]));
        }
        
        sort(metric_order.begin(), metric_order.end(), comp);

        for (int i = 0; i < n; i++) {
            if (i > 0) cout << " = ";
            cout << metric_order[i].first << metric_order[i].second;
        }
        cout << "\n";
    }

    return 0;
}
