// BOJ 11917 - 이상한 수열
// 난이도: Gold III
// 푼 날짜: 2023-10-02
// https://www.acmicpc.net/problem/11917

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n + 1);
    vector<bool> app(4000001);
    int set_size = 0;
    int max_value = -1e9;
    
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        
        max_value = max(arr[i], max_value);
        
        if (!app[arr[i] + 1000000]) {
            app[arr[i] + 1000000] = true;
            set_size++;
        }
    }
    
    int m;
    cin >> m;
    
    if (m <= n) {
        cout << arr[m];
        return 0;
    }
    
    if (max_value < set_size) {
        cout << m - n + set_size - 1 << "\n";
        return 0;
    }
    
    for (int i = n + 1; i < m; i++) {
        if (app[set_size + 1000000]) {
            cout << set_size;
            return 0;
        }
        else {
            app[set_size + 1000000] = true;
            set_size++;
        }
    }
    
    cout << set_size;
}
