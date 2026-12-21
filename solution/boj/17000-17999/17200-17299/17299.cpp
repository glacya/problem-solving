// BOJ 17299 - 오등큰수
// 난이도: Gold III
// 푼 날짜: 2023-11-21
// https://www.acmicpc.net/problem/17299

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> freq(1000001);
    vector<int> arr(n);
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        
        freq[x]++;
        arr[i] = x;
    }
    
    vector<int> ngf(n);
    stack<pair<int, int>> st;
    for (int i = 0; i < n; i++) {
        int x = arr[i];
        
        while (!st.empty() && freq[st.top().first] < freq[x]) {
            ngf[st.top().second] = x;
            st.pop();
        }
        
        st.push({x, i});
    }
    
    while (!st.empty()) {
        ngf[st.top().second] = -1;
        st.pop();
    }
    
    for (int x: ngf) {
        cout << x << " ";
    }
}
