// BOJ 26974 - Range Reconstruction
// 난이도: Gold II
// 푼 날짜: 2023-10-04
// https://www.acmicpc.net/problem/26974

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    if (n == 1) {
        cout << "0";
        return 0;
    }
    
    vector<ll> minv(n);
    vector<ll> maxv(n);
    vector<ll> arr(n);
    
    vector<vector<ll>> iv(n, vector<ll>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            cin >> iv[i][j];
        }
    }
    
    arr[0] = 0;
    arr[1] = iv[0][1];
    minv[0] = 0;
    maxv[0] = arr[1];
    minv[1] = arr[1];
    maxv[1] = arr[1];
    
    for (int i = 2; i < n; i++) {
        // Calculate arr[i]
        ll arr_plus = arr[i - 1] + iv[i - 1][i];
        
        // cout << "At step " << i << ", testing new value = " << arr_plus << "\n";
        // Check if arr[i] is OK
        bool plus_ok = true;
        for (int j = 0; j < i; j++) {
            ll max_j = max(arr_plus, maxv[j]);
            ll min_j = min(arr_plus, minv[j]);
            
            // cout << "\tTesting range " << j << ", " << i << " resulted " << max_j - min_j << "\n";
            
            if (max_j - min_j != iv[j][i]) {
                plus_ok = false;
                break;
            }
        }
        
        if (plus_ok) {
            arr[i] = arr[i - 1] + iv[i - 1][i];
            // cout << "Was positive, arr[" << i << "] = " << arr[i] << "\n";
        }
        else {
            arr[i] = arr[i - 1] - iv[i - 1][i];
            // cout << "Was negative, arr[" << i << "] = " << arr[i] << "\n";
        }
        
        // Update minv and maxv
        for (int j = 0; j < i; j++) {
            minv[j] = min(minv[j], arr[i]);
            maxv[j] = max(maxv[j], arr[i]);
            
            // cout << "\tupdated minv[" << j << "] = " << minv[j] << "\n";
            // cout << "\tupdated maxv[" << j << "] = " << maxv[j] << "\n";
        }
        
        minv[i] = arr[i];
        maxv[i] = arr[i];
    }
    
    ll loc_max = -1e18;
    ll loc_min = 1e18;
    for (ll a: arr) {
        loc_max = max(loc_max, a);
        loc_min = min(loc_min, a);
    }
    
    for (ll a: arr) {
        cout << a - (loc_max + loc_min) / 2 << " ";
    }
}
