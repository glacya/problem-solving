// BOJ 22963 - 3초 정렬
// 난이도: Gold I
// 푼 날짜: 2023-10-06
// https://www.acmicpc.net/problem/22963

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
        cout << "YES\n0";
        return 0;
    }
    
    vector<int> arr(n);
    vector<int> lis(1);
    vector<int> pos(n);
    
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    int len = 1;
    lis[0] = arr[0];
    pos[0] = 0;
    
    for (int i = 1; i < n; i++) {
        auto it = upper_bound(lis.begin(), lis.end(), arr[i]);
        pos[i] = distance(lis.begin(), it);
        
        if (it == lis.end()) {
            lis.push_back(arr[i]);
            len++;
        }
        else {
            *it = arr[i];
        }
    }
    
    // cout << len << "\n";
    // for (int i = 0; i < len; i++) {
    //     cout << lis[i] << " ";
    // }
    // cout << "\n";
    // for (int i = 0; i < n; i++) {
    //     cout << pos[i] << " ";
    // }
    // cout << "\n";
    
    if (n - len > 3) {
        cout << "NO";
        return 0;
    }
    
    cout << "YES\n" << n - len << "\n";
    
    len--;
    vector<int> trans;
    for (int i = n - 1; i >= 0; i--) {
        if (pos[i] != len) {
            trans.push_back(i + 1);
        }
        else {
            for (int x: trans) {
                cout << x << " " << arr[i] << "\n";
            }
            trans = vector<int>();
            len--;
        }
    }
    
    for (int x: trans) {
        cout << x << " 1\n";
    }
}
