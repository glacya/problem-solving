// BOJ 10750 - Censoring
// 난이도: Gold IV
// 푼 날짜: 2023-12-02
// https://www.acmicpc.net/problem/10750

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    string s;
    cin >> s;
    
    string censor;
    cin >> censor;
    
    int m = censor.size();
    deque<char> dq;
    stack<char> st;
    
    for (char c: s) {
        dq.push_back(c);
        
        for (int i = m - 1; i >= 0; i--) {
            if (dq.empty() || dq.back() != censor[i]) {
                while (!st.empty()) {
                    dq.push_back(st.top());
                    st.pop();
                }
                break;
            }
            st.push(dq.back());
            dq.pop_back();
        }
        
        while (!st.empty()) st.pop();
    }
    
    while (!dq.empty()) {
        cout << dq.front();
        dq.pop_front();
    }
}
