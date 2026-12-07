// BOJ 10813 - 공 바꾸기
// 난이도: Bronze II
// 푼 날짜: 2023-12-07
// https://www.acmicpc.net/problem/10813

#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) arr[i] = i;
    
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        
        swap(arr[u], arr[v]);
    }
    
    for (int i = 1; i <= n; i++) {
        cout << arr[i] << " ";
    }
}
