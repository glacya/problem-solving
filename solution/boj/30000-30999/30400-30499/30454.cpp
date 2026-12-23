// BOJ 30454 - 얼룩말을 찾아라!
// 난이도: Bronze III
// 푼 날짜: 2023-11-05
// https://www.acmicpc.net/problem/30454

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, l;
    cin >> n >> l;
    
    int max_lines = 0;
    int zebra = 0;
    
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        char last = '0';
        int lines = 0;
        for (char c: s) {
            if (last == '1') {
                if (c == '0') {
                    lines++;
                }
            }
            
            last = c;
        }
        
        if (last == '1') lines++;
        
        if (lines > max_lines) {
            zebra = 1;
            max_lines = lines;
        }
        else if (lines == max_lines) {
            zebra++;
        }
    }
    
    cout << max_lines << " " << zebra;
}
