// BOJ 30046 - HJS
// 난이도: Silver III
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/30046

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<string> str(3);
    // The entry is in if e1 < e2
    map<char, char> large;
    for (int i = 0; i < 3; i++) {
        cin >> str[i];
    }
    
    if (str[0] == str[1] || str[0] == str[2] || str[1] == str[2]) {
        cout << "Hmm...";
        return 0;
    }
    
    bool f2 = false;;
    bool l2 = false;
    for (int i = 0; i < n; i++) {
        char c1 = str[0][i];
        char c2 = str[1][i];
        char c3 = str[2][i];
        
        if (f2) {
            if (c1 != c2) {
                if (large[c2] == c1) {
                    cout << "Hmm...";
                }
                else {
                    cout << "HJS! HJS! HJS!";
                }
                return 0;   
            }
            else continue;
        }
        
        if (l2) {
            if (c2 != c3) {
                if (large[c3] == c2) {
                    cout << "Hmm...";
                }
                else {
                    cout << "HJS! HJS! HJS!";
                }
                return 0;
            }
            else continue;
        }
        
        if (c1 != c2 && c2 != c3 && c1 != c3) {
            cout << "HJS! HJS! HJS!";
            return 0;
        }
        else if (c1 == c3 && c1 != c2) {
            cout << "Hmm...";
            return 0;
        }
        else if (c1 == c2 && c1 != c3) {
            f2 = true;
            large[c1] = c3;
        }
        else if (c2 == c3 && c1 != c2) {
            l2 = true;
            large[c1] = c2;
        }
    }
    
    return 0;
}
