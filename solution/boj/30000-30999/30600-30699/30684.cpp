// BOJ 30684 - 모르고리즘 회장 정하기
// 난이도: Bronze II
// 푼 날짜: 2023-11-19
// https://www.acmicpc.net/problem/30684

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    string s = "ZZZ";
    
    int n;
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        string x;
        cin >> x;
        
        if (x.size() == 3) {
            s = min(s, x);
        }
    }
    cout << s;
}
