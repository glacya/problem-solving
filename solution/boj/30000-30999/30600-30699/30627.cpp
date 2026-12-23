// BOJ 30627 - 삼월 초하루
// 난이도: Gold II
// 푼 날짜: 2023-11-12
// https://www.acmicpc.net/problem/30627

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

ll mod = 1e9 + 7;

ll power(ll x, ll p) {
    ll r = 1;
    ll f = x;
    
    while (p > 0) {
        if (p % 2) r = (r * f) % mod;
        
        f = (f * f) % mod;
        p /= 2;
    }
    
    return r;
}

stack<pair<int, int>> st;
set<vector<pair<int, int>>> record;

void dfs(vector<pair<int, int>> &curr, vector<pair<int, int>> &target) {
    if (curr == target) {
        stack<pair<int, int>> st2;
        
        while (!st.empty()) {
            pair<int, int> p = st.top();
            st.pop();
            st2.push(p);
        }
        
        cout << st2.size() << "\n";
        
        while (!st2.empty()) {
            cout << st2.top().first << " " << st2.top().second << "\n";
            st2.pop();
        }
        exit(0);
    }
    
    record.insert(curr);
    
    int ep = 0;
    for (int i = 0; i < 3; i++) {
        if (curr[i].second == -1) {
            ep = i;
            break;
        }
    }
    
    for (int i = 0; i < 3; i++) {
        if (curr[i].second != -1) {
            swap(curr[i], curr[ep]);
            curr[ep].first -= 5;
            
            if (curr[ep].first > 0 && record.find(curr) == record.end()) {
                st.push({i + 1, ep + 1});
                
                assert(st.size() < 41);
                dfs(curr, target);
                st.pop();
            }
            
            curr[ep].first += 5;
            swap(curr[i], curr[ep]);
        }
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> t(3);
    cin >> t[0] >> t[1];
    
    vector<pair<int, int>> target(3);
    int p1 = 0;
    int p2 = 0;
    
    for (int i = 0; i < 3; i++) {
        int x;
        cin >> x;
        
        target[i] = (x == 0) ? make_pair(0, -1) : make_pair(t[x - 1], x - 1);
    }
    
    vector<pair<int, int>> curr(3);
    curr[0] = {100, 0};
    curr[1] = {100, 1};
    curr[2] = {0, -1};
    
    if (curr == target) {
        cout << 0;
        return 0;
    }
    
    dfs(curr, target);
    
    cout << -1;
}
