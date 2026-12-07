// BOJ 11585 - 속타는 저녁 메뉴
// 난이도: Platinum V
// 푼 날짜: 2023-11-29
// https://www.acmicpc.net/problem/11585

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int gcd(int a, int b) {
    if (a < b) swap(a, b);
    
    if (a == b) return a;
    if (b == 0) return a;
    if (b == 1) return 1;
    return gcd(b, a % b);
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    string s(n * 2, '0');
    string p(n, '0');
    
    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        
        s[i] = c;
        s[i + n] = c;
    }
    
    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        
        p[i] = c;
    }
    
    vector<int> fail(n);
    for (int i = 1, j = 0; i < n; i++) {
        while (j > 0 && p[i] != p[j]) {
            j = fail[j - 1];
        }
        
        if (p[i] == p[j]) {
            fail[i] = ++j;
        }
    }
    
    int cnt = 0;
    for (int i = 1, j = 0; i < n * 2; i++) {
        while (j > 0 && s[i] != p[j]) {
            j = fail[j - 1];
        }
        
        if (s[i] == p[j]) {
            if (++j == n) {
                cnt++;
                j = fail[j - 1];
            }
        }
    }
    
    int g = gcd(cnt, n);
    cout << cnt / g << '/' << n / g;
}
