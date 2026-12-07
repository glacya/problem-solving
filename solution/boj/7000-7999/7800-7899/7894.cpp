// BOJ 7894 - 큰 수
// 난이도: Gold IV
// 푼 날짜: 2023-10-02
// https://www.acmicpc.net/problem/7894

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    vector<ll> digits(10000001);
    
    long double x = 0.0;
    for (ll i = 1; i <= 10000000; i++) {
        x += log10((long double) i);
        digits[i] = floor(x) + 1;
    }
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        cout << digits[n] << "\n";
    }
}
