// BOJ 30160 - 제곱 가중치
// 난이도: Gold V
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/30160

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<ll> a(n);
    vector<ll> b(n);
    vector<ll> c(n);
    vector<ll> acc(n);
    
    ll s = 0;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        
        a[i] = x;
        
        s += x;
        acc[i] = s;
    }
    
    for (int i = 0; i < n - 1; i++) {
        c[i] = acc[i] * 2 + a[i + 1];
    }
    b[0] = a[0];
    for (int i = 1; i < n; i++) {
        b[i] = b[i - 1] + c[i - 1];
    }
    
    ll fin = 0;
    for (int i = 0; i < n; i++) {
        fin += b[i];
        cout << fin << " ";
    }
}
