// BOJ 14959 - Slot Machines
// 난이도: Platinum III
// 푼 날짜: 2023-11-29
// https://www.acmicpc.net/problem/14959

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    vector<int> fail(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[n - 1 - i];
    }
    
    int k = n - 1;
    int p = 1;
    for (int i = 1, j = 0; i < n; i++) {
        while (j > 0 && arr[i] != arr[j]) {
            j = fail[j - 1];
        }
        
        if (arr[i] == arr[j]) {
            fail[i] = ++j;
        }
        
        int ki = n - i - 1;
        int pi = i + 1 - fail[i];
        
        if (k + p > ki + pi || (k + p == ki + pi && p > pi)) {
            k = ki;
            p = pi;
        }
    }
    
    cout << k << " " << p;
}
