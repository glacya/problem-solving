// BOJ 26086 - 어려운 스케줄링
// 난이도: Gold III
// 푼 날짜: 2023-11-16
// https://www.acmicpc.net/problem/26086

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, q, k;
    cin >> n >> q >> k;
    
    deque<int> dq1, dq2;
    set<int> s;
    
    bool rev = false;
    while (q--) {
        int t;
        cin >> t;
        
        if (t == 0) {
            int x;
            cin >> x;
            
            if (rev) {
                dq2.push_front(x);
            }
            else {
                dq1.push_front(x);
            }
        }
        else if (t == 1) {
            while (!dq1.empty()) {
                int v = dq1.front();
                s.insert(v);
                
                dq1.pop_front();
            }
            
            while (!dq2.empty()) {
                int v = dq2.front();
                s.insert(v);
                
                dq2.pop_front();
            }
            
            rev = false;
        }
        else if (t == 2) {
            rev = !rev;
        }
    }
    
    int v = -1;
    for (int i = 0; i < k; i++) {
        if (rev) {
            if (!dq2.empty()) {
                v = dq2.front();
                dq2.pop_front();
            }
            else if (!s.empty()) {
                auto it = s.end();
                it--;
                
                v = *it;
                s.erase(it);
            }
            else {
                v = dq1.back();
                dq1.pop_back();
            }
        }
        else {
            if (!dq1.empty()) {
                v = dq1.front();
                dq1.pop_front();
            }
            else if (!s.empty()) {
                auto it = s.begin();
                
                v = *it;
                s.erase(it);
            }
            else {
                v = dq2.back();
                dq2.pop_back();
            }
        }
    }
    cout << v;
}
