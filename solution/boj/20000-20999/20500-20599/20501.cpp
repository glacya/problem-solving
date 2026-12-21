// BOJ 20501 - Facebook
// 난이도: Gold II
// 푼 날짜: 2023-10-20
// https://www.acmicpc.net/problem/20501

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<bitset<2000>> bs(n);
    
    for (int i = 0; i < n; i++) {
        cin >> bs[i];
    }
    
    int q;
    cin >> q;
    
    while (q--) {
        int u, v;
        cin >> u >> v;
        
        cout << (bs[u - 1] & bs[v - 1]).count() << "\n";
    }
}
