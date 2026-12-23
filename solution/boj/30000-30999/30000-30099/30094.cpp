// BOJ 30094 - 그래서 나는 사진을 그만두었다
// 난이도: Gold II
// 푼 날짜: 2023-09-27
// https://www.acmicpc.net/problem/30094

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    ll mod = 998244353;
    
    vector<ll> f(n + 1);
    f[0] = 1;
    for (ll i = 1; i <= n; i++) {
        f[i] = (i * f[i - 1]) % mod;
    }
    
    ll sum_base = 0;
    vector<pair<ll, ll>> rating(n);
    for (ll i = 0; i < n; i++) {
        ll c, a;
        cin >> c >> a;
        
        sum_base += n * a - c;
        
        rating[i] = make_pair(c - a, i + 1);
    }
    
    sort(rating.begin(), rating.end());
    
    ll cases = 1;
    ll max_sum = sum_base;
    ll min_sum = sum_base;
    ll succ_val = 1;
    ll prev = rating[0].first - 1;
    for (ll i = 0; i < n; i++) {
        if (rating[i].first == prev) {
            succ_val++;
        }
        else {
            cases = (cases * f[succ_val]) % mod;
            succ_val = 1;
        }
        prev = rating[i].first;
        
        min_sum = (min_sum + rating[i].first * (n - i));
        max_sum = (max_sum + rating[i].first * (i + 1));
    }
    
    if (succ_val > 1) {
        cases = (cases * f[succ_val]) % mod;
    }
    
    cout << min_sum << " " << cases << "\n";
    for (ll i = n - 1; i >= 0; i--) {
        cout << rating[i].second << " ";
    }
    cout << "\n" << max_sum << " " << cases << "\n";
    for (ll i = 0; i < n; i++) {
        cout << rating[i].second << " ";
    }
}
