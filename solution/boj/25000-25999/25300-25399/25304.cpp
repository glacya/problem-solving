// BOJ 25304 - 영수증
// 난이도: Bronze IV
// 푼 날짜: 2023-11-19
// https://www.acmicpc.net/problem/25304

#include <bits/stdc++.h>

#define ll long long
using namespace std;
int main() {
    ll x;
    int n;
    cin >> x >> n;
    
    ll t = 0;
    for (int i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        
        t += a * b;
    }
    
    if (x == t) cout << "Yes";
    else cout << "No";
}
