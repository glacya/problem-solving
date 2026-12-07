// BOJ 10811 - 바구니 뒤집기
// 난이도: Bronze II
// 푼 날짜: 2024-01-07
// https://www.acmicpc.net/problem/10811

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<int> bag(n + 1);
    for (int i = 1; i <= n; i++) bag[i] = i;
    
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        
        for (int j = a; j <= (a + b) / 2; j++) {
            swap(bag[j], bag[a + b - j]);
        }
    }
    
    for (int i = 1; i <= n; i++) {
        cout << bag[i] << " ";
    }
}
