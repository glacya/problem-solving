// BOJ 9332 - Digital Content Protection
// 난이도: Gold II
// 푼 날짜: 2024-01-03
// https://www.acmicpc.net/problem/9332

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    set<ull> forbids;
    
    for (int i = 0; i < m; i++) {
        ull x;
        cin >> x;
        
        while (x > 0 && forbids.find(x) == forbids.end()) {
            forbids.insert(x);
            // cout << "inserted " << x << "\n";
            x /= 2;
        }
    }
    
    queue<ull> q;
    q.push(1);
    
    while (!q.empty()) {
        ull v = q.front();
        q.pop();
        
        // cout << "Watching value " << v << "\n";
        
        if (forbids.find(v) == forbids.end()) {
            cout << v << " ";
        }
        else {
            ull v1 = v * 2;
            ull v2 = v1 + 1;
            
            if (v1 < (1ull << (n + 1))) {
                q.push(v1);
                q.push(v2);
            }
        }
    }
}
