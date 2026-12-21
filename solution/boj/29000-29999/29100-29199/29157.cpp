// BOJ 29157 - 폭탄 피하기
// 난이도: Platinum V
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/29157

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1000000007;

vector<ll> f;
vector<ll> invf;

bool cmp(const pair<ll, ll> &p1, const pair<ll, ll> &p2) {
    if (p1.first == p2.first) {
        return p1.second < p2.second;
    }
    return p1.first < p2.first;
}

ll get_inv(ll x) {
    ll fr = x;
    ll p = mod - 2;
    ll res = 1;
    
    while (p) {
        if (p % 2) res = (res * fr) % mod;
        fr = (fr * fr) % mod;
        p /= 2;
    }
    return res;
}

ll ncr(ll n, ll r) {
    // cout << "ncr(" << n << ", " << r << ")\n";
    if (n < r) {
        return 0;
    }
    
    if (n < 0 || r < 0) {
        return 0;
    }
    
    ll up = f[n];
    ll down = (invf[n - r] * invf[r]) % mod;
    
    // cout << "returned " << (up * down ) % mod << "\n";
    return (up * down) % mod;
}

int main() {
    fastio;
    
    int n, m, k;
    cin >> n >> m >> k;
    vector<pair<ll, ll>> bombs(k);
    f = vector<ll>(n + m + 1);
    invf = vector<ll>(n + m + 1);
    
    for (int i = 0; i < k; i++) {
        ll x, y;
        cin >> x >> y;
        
        bombs[i] = make_pair(x, y);
    }
    
    sort(bombs.begin(), bombs.end(), cmp);
    
    f[0] = 1;
    for (int i = 1; i <= n + m; i++) {
       f[i] = f[i - 1] * i;
       f[i] %= mod;
    }
    
    invf[0] = 1;
    invf[n + m] = get_inv(f[n + m]);
    
    for (int i = n + m - 1; i >= 1; i--) {
        invf[i] = invf[i + 1] * (i + 1);
        invf[i] %= mod;
    }
    
    ll total = ncr(n + m, n);
    for (int i = 1; i < (1 << k); i++) {
        int bits = 0;
        int bm = 1;
        vector<int> bs;
        for (int d = 0; d < k; d++) {
            if (i & bm) {
                bits++;
                bs.push_back(d);
            }
            bm <<= 1;
        }
        
        ll cases = 1;
        pair<ll, ll> pb = make_pair(0, 0);
        for (int z = 0; z < bs.size(); z++) {
            pair<ll, ll> nb = bombs[bs[z]];
            ll h = nb.first - pb.first;
            ll w = nb.second - pb.second;
            
            cases = (cases * ncr(h + w, w)) % mod;
            
            pb = nb;
        }
        
        ll h = n - pb.first;
        ll w = m - pb.second;
        cases = (cases * ncr(h + w, w)) % mod;
        
        // cout << bitset<20>(i) << ": " << cases << "\n";
        
        if (bits % 2) {
            total = (total + mod - cases) % mod;
        }
        else {
            total = (total + cases) % mod;
        }
    }
    
    cout << total << "\n";
}
