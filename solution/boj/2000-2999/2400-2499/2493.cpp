// BOJ 2493 - 탑
// 난이도: Gold V
// 푼 날짜: 2023-10-03
// https://www.acmicpc.net/problem/2493

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    stack<pair<int, int>> st;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        
        if (st.empty()) {
            cout << "0 ";
        }
        else {
            while (!st.empty() && st.top().first < x) {
                st.pop();
            }
            
            if (st.empty()) cout << "0 ";
            else cout << st.top().second << " ";
        }
        st.push(make_pair(x, i));
    }
    
    return 0; 
}
