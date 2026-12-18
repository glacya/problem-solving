// BOJ 15926 - 현욱은 괄호왕이야!!
// 난이도: Gold III
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/15926

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    ll n;
    cin >> n;
    
    int global = 0;
    
    string s;
    cin >> s;

    stack<int> st;
    st.push(0);

    int depth = 0;
    for (char c: s) {
        if (c == '(') {
            st.push(0);
            depth++;
        }
        else {
            depth--;
            if (depth < 0) {
                while (!st.empty()) {
                    st.pop();
                }
                st.push(0);
                depth = 0;
            }
            else {
                int t = st.top();
                st.pop();

                int &nt = st.top();
                nt += t + 2;

                global = max(global, nt);
            }
            
        }
    }
    
    cout << global;

    return 0;
}
