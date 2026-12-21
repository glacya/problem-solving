// BOJ 24903 - $\textbf{multiple}\text{ edges}$
// 난이도: Unrated
// 푼 날짜: 2023-10-11
// https://www.acmicpc.net/problem/24903

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, q;
    cin >> n >> q;
    
    int a = n;
    int b = n - 1;
    bool c = true;
    while (q--) {
        cout << (c ? b : a) << "\n";
        c = !c;
    }
}
