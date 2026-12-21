// BOJ 26601 - 가장 작은 수
// 난이도: Gold I
// 푼 날짜: 2023-11-19
// https://www.acmicpc.net/problem/26601

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 2000003;

ll pw(ll x, ll p) {
    ll r = 1;
    ll f = x;
    
    while (p) {
        if (p % 2) r = (r * f) % mod;
        f = (f * f) % mod;
        
        p /= 2;
    }
    return r;
}

double to_log(const pair<ll, ll> &p) {
    return p.second * log(p.first);
}

struct cmp {
    bool operator()(const pair<ll, ll> &p1, const pair<ll, ll> &p2) const {
        return to_log(p1) > to_log(p2);
    }
};

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    ll k = 1500000;
    vector<int> is_prime(k);
    vector<ll> primes;
    
    int pi = 0;
    for (ll i = 2; i <= k; i++) {
        if (is_prime[i] == 0) {
            primes.push_back(i);
            is_prime[i] = pi++;
            
            for (ll j = 2; i * j <= k; j++) {
                is_prime[i * j] = -1;
            }
        }
    }
    
    vector<ll> ps(n, 1);
    priority_queue<pair<ll, ll>, vector<pair<ll, ll>>, cmp> pq;
    
    for (ll p: primes) {
        pq.push({p, 2});
    }
    
    for (int i = n - 1; i >= 0; i--) {
        pair<ll, ll> pt = pq.top();
        ll pr = primes[i];
        pair<ll, ll> temp = {pr, 1};
        
        if (to_log(pt) < to_log(temp)) {
            ps[is_prime[primes[i]]] = 0;
            ps[is_prime[pt.first]] += pt.second;
            pq.pop();
            pq.push({pt.first, pt.second << 1});
        }
    }
    
    ll result = 1;
    for (int i = 0; i < n; i++) {
        // cout << primes[i] << " " << ps[i] << "\n";
        result = (result * pw(primes[i], ps[i])) % mod;
    }
    cout << result;
}
