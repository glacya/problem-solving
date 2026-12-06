// BOJ 2513 - 통학버스
// 난이도: Gold III
// 푼 날짜: 2024-01-15
// https://www.acmicpc.net/problem/2513

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, k, s;
    cin >> n >> k >> s;
    
    vector<pair<int, int>> ap(n);
    
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        
        ap[i] = {a, b};
    }
    
    sort(ap.begin(), ap.end());
    
    int min_dist = 0;
    int rem = 0;
    int i = 0;
    while (i < n) {
        if (ap[i].first > s) break;
        
        if (rem) {
            int sub = min(rem, ap[i].second);
            
            rem -= sub;
            ap[i].second -= sub;
        }
        
        if (rem == 0 && ap[i].second > 0) {
            rem = (k - ap[i].second % k) % k;
            min_dist += ((ap[i].second - 1) / k + 1) * 2 * (s - ap[i].first);
            
            // cout << "Pick up at " << ap[i].first << "\n";
            // cout << "  got " << ((ap[i].second - 1) / k + 1) * 2 * (s - ap[i].first) << "\n";
            // cout << "  remainder is " << rem << "\n";
        }
        
        i++;
    }
    
    rem = 0;
    i = n - 1;
    while (i >= 0) {
        if (ap[i].first < s) break;
        
        if (rem) {
            int sub = min(rem, ap[i].second);
            
            rem -= sub;
            ap[i].second -= sub;
        }
        
        if (rem == 0 && ap[i].second > 0) {
            rem = (k - ap[i].second % k) % k;
            min_dist += ((ap[i].second - 1) / k + 1) * 2 * (ap[i].first - s);
            
            // cout << "Pick up at " << ap[i].first << "\n";
            // cout << "  got " << ((ap[i].second - 1) / k + 1) * 2 * (ap[i].first - s) << "\n";
            // cout << "  remainder is " << rem << "\n";
        }
        
        
        i--;
    }
    
    cout << min_dist;
}
