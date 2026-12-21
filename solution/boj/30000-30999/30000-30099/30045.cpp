// BOJ 30045 - ZOAC 6
// 난이도: Bronze IV
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/30045

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    int c = 0;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        if (s.find("OI") != string::npos || s.find("01") != string::npos) {
            c++;
        }
    }
    cout << c;
    
    return 0;
}
