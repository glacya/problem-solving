// BOJ 2694 - 합이 같은 구간
// 난이도: Gold III
// 푼 날짜: 2023-09-30
// https://www.acmicpc.net/problem/2694

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        vector<int> arr(n);
        vector<int> prefix(n);
        int total = 0;
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
            total += arr[i];
            if (i > 0) prefix[i] = prefix[i - 1] + arr[i];
            else prefix[i] = arr[i];
        }
        
        int min_interval = total;
        for (int i = 0; i < n; i++) {
            int pref = prefix[i];
            if (total % pref) continue;
            if (total / pref > n - i) continue;
            
            int interval_sum = 0;
            bool succ = true;
            for (int j = i + 1; j < n; j++) {
                interval_sum += arr[j];
                
                if (interval_sum == pref) {
                    interval_sum = 0;
                    
                    if ((total - prefix[j]) / pref > n - j - 1) {
                        succ = false;
                        break;
                    }
                }
                else if (interval_sum > pref) {
                    succ = false;
                    break;
                }
            }
            
            if (succ) min_interval = min(min_interval, pref);
        }
        
        cout << min_interval << "\n";
    }
}
