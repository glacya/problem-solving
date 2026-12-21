// BOJ 29752 - 최장 스트릭
// 난이도: Bronze III
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29752

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    int ms = 0;
    int cs = 0;
    
    for (int i = 0; i < n; i++){
        int x;
        cin >> x;
        
        if (x) {
            cs++;
            ms = max(ms, cs);
        }
        else {
            cs = 0;
        }
    }
    cout << ms;
}
