// BOJ 9475 - 파스칼 제곱
// 난이도: Platinum III
// 푼 날짜: 2023-06-15
// https://www.acmicpc.net/problem/9475

#include <iostream>

using namespace std;

typedef unsigned long long ll;

ll pow(ll base, ll x) {
    ll ans = 1;
    ll fr = base;
    
    ll y = x;
    while (y) {
        if (y % 2) ans *= fr;
        fr *= fr;
        y /= 2;
    }
    return ans;
}

ll comb(ll n, ll r) {
    if (r > n) return 0;
    
    ll num = n - r;
    if (num > r) {
        num = r;
    }
    
    if (num == 0) return 1;
    
    ll ans = 1;
    
    ll up = n - num + 1;
    ll down = 1;
    while (up <= n || down <= num) {
        if (down <= num && ans % down == 0) {
            ans /= down++;
        }
        else {
            if (down <= num && up % down == 0) {
                ans *= (up / down);
                up++;
                down++;
            }
            else {
                ans *= up++;
            }
        }
        // cout << ans << "\n";
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int t;
    cin >> t;
    
    for (int i = 0; i < t; i++) {
        ll a, p, r, c;
        cin >> a >> p >> r >> c;
        
        ll ans = comb(r, c);
        ans *= pow(p, r - c);
        cout << a << " " << ans << "\n";
    }

    return 0;
}
