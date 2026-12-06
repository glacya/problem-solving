// BOJ 4354 - 문자열 제곱
// 난이도: Platinum V
// 푼 날짜: 2023-11-25
// https://www.acmicpc.net/problem/4354

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        string s;
        cin >> s;
        
        if (s == ".") break;
        
        int n = s.size();
        vector<int> fail(n);
        
        for (int i = 1, j = 0; i < n; i++) {
            while (j > 0 && s[i] != s[j]) {
                j = fail[j - 1];
            }
            
            if (s[i] == s[j]) {
                fail[i] = ++j;
            }
        }
        
        // for (int i = 0; i < n; i++) {
        //     cout << fail[i] << " ";
        // }
        // cout << "\n";
        
        int rep = 0;
        int f = n;
        int period = n - fail[n - 1];
        while (f > 0) {
            if (f == period) {
                f = 0;
                rep++;
                break;
            }
            else if (f - fail[f - 1] != period) {
                rep = 1;
                break;
            }
            
            f = fail[f - 1];
            // cout << "Leaping " << f << "\n";
            rep++;
        }
        cout << rep << "\n";
    }
}
