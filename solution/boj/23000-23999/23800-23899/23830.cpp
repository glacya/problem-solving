// BOJ 23830 - 제기차기
// 난이도: Gold IV
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/23830

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<ll> score(n);
    ll total = 0;
    for (int i = 0; i < n; i++) {
        cin >> score[i];
        total += score[i];
    }
    
    sort(score.begin(), score.end());
    
    ll p, q, r, s;
    cin >> p >> q >> r >> s;
    
    if (total + (ll) n * q < s) {
        cout << -1;
        return 0;
    }
    
    ll left = 0;
    ll right = score.back() + 1;
    while (left + 1 < right) {
        ll mid = (left + right) / 2;
        
        auto it1 = lower_bound(score.begin(), score.end(), mid);
        auto it2 = upper_bound(score.begin(), score.end(), mid + r);
        
        ll d1 = distance(score.begin(), it1);
        ll d2 = distance(it2, score.end());
        
        ll score_now = total - p * d2 + q * d1;
        
        if (score_now >= s) {
            right = mid;
        }
        else {
            left = mid;
        }
    }
    cout << right;
    
    return 0;
}
