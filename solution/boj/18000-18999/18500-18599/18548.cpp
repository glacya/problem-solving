// BOJ 18548 - Word Squared
// 난이도: Gold II
// 푼 날짜: 2024-01-05
// https://www.acmicpc.net/problem/18548

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    vector<vector<int>> ans(n * 2 - 1, vector<int>(n * 2 - 1, -1));
    
    int offset = 0;
    for (int i = 0; i < n * 2 - 1; i++) {
        for (int j = 0; j < n; j++) {
            ans[i][offset + j] = arr[j];
            ans[offset + j][i] = arr[j];
        }
        
        offset = (offset + n - 1) % n;
    }
    
    cout << n * 2 - 1 << "\n";
    
    for (auto v: ans) {
        for (auto x: v) {
            cout << (x == -1 ? 1 : x) << " ";
        }
        cout << "\n";
    }
}
