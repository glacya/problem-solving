// BOJ 23253 - 자료구조는 정말 최고야
// 난이도: Silver V
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/23253

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;
        
        int prev = n + 1;
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            
            if (prev < x) {
                cout << "No";
                return 0;
            }
            
            prev = x;
        }
    }
    
    cout << "Yes";
}
