// BOJ 11584 - 저 집합은 해로운 집합이다
// 난이도: Gold III
// 푼 날짜: 2023-10-06
// https://www.acmicpc.net/problem/11584

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        ll a, b;
        cin >> a >> b;
        
        if (!(a / b == 0 || a == b)) {
            cout << "0\n";
            continue;
        }
        
        ll left = 0;
        ll right = 59049;
        ll denom = 59049;
        
        int n = 1;
        bool found = false;
        while (n <= 10) {
            ll lb = (2 * left + right) / 3;
            ll rb = (left + 2 * right) / 3;
            
            if (lb * b < a * denom && rb * b > a * denom) {
                found = true;
                cout << n << "\n";
                break;
            }
            
            if (a * denom <= b * lb) {
                right = lb;
            }
            else {
                left = rb;
            }
            
            n++;
        }
        
        if (!found) {
            cout << "-1\n";
        }
    }
}
