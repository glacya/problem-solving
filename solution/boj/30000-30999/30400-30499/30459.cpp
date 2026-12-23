// BOJ 30459 - 현수막 걸기
// 난이도: Gold V
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30459

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    ll r;
    cin >> n >> m >> r;
    
    ll max_area = -1;
    
    vector<ll> points(n);
    vector<ll> flags(m);
    
    for (int i = 0; i < n; i++) {
        cin >> points[i];
    }
    
    for (int i = 0; i < m; i++) {
        cin >> flags[i];
    }
    
    sort(flags.begin(), flags.end());
    
    ll min_base = 1e18;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll base = abs(points[i] - points[j]);
            
            min_base = min(min_base, base);
            
            int left = 0;
            int right = m;
            
            if (base * flags[0] > r * 2) continue;
            
            while (left + 1 < right) {
                int mid = (left + right) / 2;
                
                if (flags[mid] * base <= r * 2) {
                    left = mid;
                }
                else {
                    right = mid;
                }
            }
            
            max_area = max(max_area, base * flags[left]);
        }
    }
    
    if (min_base * flags[0] > r * 2) {
        cout << -1;
        return 0;
    }
    
    cout << max_area / 2 << (max_area % 2 ? ".5" : ".0");
}
