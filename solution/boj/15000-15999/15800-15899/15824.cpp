// BOJ 15824 - 너 봄에는 캡사이신이 맛있단다
// 난이도: Gold II
// 푼 날짜: 2023-06-15
// https://www.acmicpc.net/problem/15824

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;

constexpr ll mod = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll n;
    cin >> n;
    
    vector<ll> a(n);
    
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    sort(a.begin(), a.end());
    
    ll ans = 0;
    
    ll asum = 0;
    ll p2 = 1;
    for (int i = 0; i < n - 1; i++) {
        asum = (asum + 3 * mod + a[n - i - 1] - a[i]) % mod;
        ans = (ans + asum * p2) % mod;
        p2 = (p2 * 2) % mod;
    }
    cout << ans;

    return 0;
}
