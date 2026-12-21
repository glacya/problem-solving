// BOJ 17298 - 오큰수
// 난이도: Gold IV
// 푼 날짜: 2023-11-21
// https://www.acmicpc.net/problem/17298

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> nge(n);
    stack<pair<int, int>> st;
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        while (!st.empty() && st.top().first < x) {
            nge[st.top().second] = x;
            st.pop();
        }
        
        st.push({x, i});
    }
    
    while (!st.empty()) {
        pair<int, int> t = st.top();
        st.pop();
        
        nge[t.second] = -1;
    }
    
    for (int i = 0; i < n; i++) {
        cout << nge[i] << " ";
    }
}
