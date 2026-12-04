// BOJ 21886 - Countdown
// 난이도: Gold III
// 푼 날짜: 2023-09-28
// https://www.acmicpc.net/problem/21886

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    ll n, sl;
    cin >> n >> sl;
    xll s = (xll) sl;
    
    vector<ll> prefix(n + 1);
    vector<ll> moment(n + 1);
    moment[0] = -1;
    for (ll i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        
        moment[i] = x;
        prefix[i] = prefix[i - 1] + x;
    }
    
    xll left = 0;
    xll right = 1e19;
    
    while (left + 1 < right) {
        xll mid = (left + right) / 2;
        auto it = lower_bound(moment.begin(), moment.end(), mid);
        ll dist = distance(moment.begin(), it) - 1;
        xll value = (xll) dist * mid - (xll) prefix[dist];
        if (value <= s) {
            left = mid;
        }
        else {
            right = mid;
        }
    }
    cout << (ll) left;
}
