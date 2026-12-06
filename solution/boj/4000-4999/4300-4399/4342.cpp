// BOJ 4342 - 유클리드 게임
// 난이도: Gold II
// 푼 날짜: 2023-10-05
// https://www.acmicpc.net/problem/4342

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        int a, b;
        cin >> a >> b;
        
        if (a == 0 && b == 0) break;
        
        if (a == b) {
            cout << "A wins\n";
            continue;
        }
        
        bool a_selects = true;
        
        while (min(a, b) > 0) {
            if (a < b) swap(a, b);
            
            if (a / b == 1) {
                a_selects = !a_selects;
            }
            else {
                cout << (a_selects ? "A wins\n" : "B wins\n");
                break;
            }
            
            int x = a % b;
            a = b;
            b = x;
        }
    }
}
