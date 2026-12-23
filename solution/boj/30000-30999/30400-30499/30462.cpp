// BOJ 30462 - MEXchange
// 난이도: Gold I
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30462

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> b(n);
    vector<int> a(n);
    vector<bool> det(n);
    vector<bool> used(n + 1);
    
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }
    
    if (b[0] > 2 || b[n - 1] != n + 1) {
        cout << "No";
        return 0;
    }
    else if (b[0] == 2) {
        a[0] = 1;
        det[0] = true;
        used[1] = true;
    }
    else {
        a[0] = 1;
    }
    
    for (int i = 1; i < n; i++) {
        if (b[i] < b[i - 1]) {
            cout << "No";
            return 0;
        }
        
        if (b[i] > b[i - 1]) {
            a[i] = b[i - 1];
            det[i] = true;
            used[b[i - 1]] = true;
        }
        else {
            a[i] = b[i];
        }
    }
    
    // for (int i = 0; i < n; i++) {
    //     cout << det[i] << " ";
    // }
    // cout << "\n";
    
    // for (int i = 0; i < n; i++) {
    //     cout << a[i] << " ";
    // }
    // cout << "\n";
    
    // for (int i = 0; i < n; i++) {
    //     cout << b[i] << " ";
    // }
    // cout << "\n";
    
    int v = n;
    for (int i = n - 1; i >= 0; i--) {
        if (det[i]) continue;
        
        while (used[v]) {
            v--;
        }
        
        if (a[i] < v) {
            a[i] = v;
            v--;
        }
        else {
            cout << "No";
            return 0;
        }
    }
    
    cout << "Yes\n";
    
    for (int i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
}
