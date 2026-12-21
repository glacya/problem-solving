// BOJ 26094 - 더 어려운 스케줄링
// 난이도: Platinum V
// 푼 날짜: 2023-11-16
// https://www.acmicpc.net/problem/26094

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n, q;
    cin >> n >> q;
    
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
        else {
            if (rev) {
                if (!dq2.empty()) {
                    cout << dq2.front() << "\n";
                    dq2.pop_front();
                }
                else if (!s.empty()) {
                    auto it = s.end();
                    it--;
                    cout << *it << "\n";
                    s.erase(it);
                }
                else {
                    cout << dq1.back() << "\n";
                    dq1.pop_back();
                }
            }
            else {
                if (!dq1.empty()) {
                    cout << dq1.front() << "\n";
                    dq1.pop_front();
                }
                else if (!s.empty()) {
                    cout << *s.begin() << "\n";
                    s.erase(s.begin());
                }
                else {
                    cout << dq2.back() << "\n";
                    dq2.pop_back();
                }
            }
        }
    }
}
