// BOJ 2473 - 세 용액
// 난이도: Gold III
// 푼 날짜: 2023-09-09
// https://www.acmicpc.net/problem/2473

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    int n;
    cin >> n;
    
    vector<ll> arr(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    sort(arr.begin(), arr.end());
    
    ll mc = 1e18;
    vector<ll> ans = {-1, -1, -1};
    
    for (int i = 0; i < n; i++) {
        int left = 0;
        int right = n - 1;
        
        while (left < right) {
            if (left == i) {
                left++;
                continue;
            }
            
            if (right == i) {
                right--;
                continue;
            }
            
            ll c = arr[left] + arr[right] + arr[i];
            if (abs(mc) > abs(c)) {
                mc = c;
                ans = {arr[left], arr[right], arr[i]};
            }
            
            if (c < 0) left++;
            else right--;
        }
    }
    
    sort(ans.begin(), ans.end());
    for (int c: ans) {
        cout << c << " ";
    }
    
    return 0;
}
