// BOJ 3015 - 오아시스 재결합
// 난이도: Platinum V
// 푼 날짜: 2023-11-23
// https://www.acmicpc.net/problem/3015

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    stack<pair<int, ll>> st;
    ll pairs = 0;
    
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        // cout << "Got number " << x << "...\n";
        
        if (!st.empty()) {
            while (!st.empty() && st.top().first < x) {
                // cout << "  Popping and adding " << st.top().first << ": " << st.top().second << "\n";
                pairs += st.top().second;
                st.pop();
            }
            
            if (!st.empty()) {
                if (st.top().first == x) {
                    pair<int, ll> ep = st.top();
                    pairs += ep.second;
                    st.pop();
                    
                    if (!st.empty()) {
                        // cout << "  Was equal top, adding larger top: " << st.top().second << "\n";
                        pairs += 1;
                    }
                    
                    st.push({ep.first, ep.second + 1});
                }
                else {
                    pairs += 1;
                    st.push({x, 1});
                }
            }
            else {
                st.push({x, 1});
            }
        }
        else {
            st.push({x, 1});
        }
        
        
        // cout << "Pairs now: " << pairs << "\n\n";
    }
    
    cout << pairs;
}
