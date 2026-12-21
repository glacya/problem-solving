// BOJ 18611 - Money Sharing
// 난이도: Gold III
// 푼 날짜: 2023-10-18
// https://www.acmicpc.net/problem/18611

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;

    int n, m;
    cin >> n >> m;
    
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    vector<char> status(n + m);
    
    ll cash = 0;
    for (int i = 0; i < n + m; i++) {
        ll x;
        cin >> x;
        
        if (x > 0) {
            cash += x;
        }
        else {
            cash += x;
            status[i] = 1;
            pq.push({x, i});
        }
        
        while (!pq.empty() && cash < 0) {
            auto p = pq.top();
            pq.pop();
            
            status[p.second] = 2;
            cash -= p.first;
        }
    }
    
    for (int i = 0; i < n + m; i++) {
        switch (status[i]) {
            case 0:
                cout << "resupplied\n";
                break;
            case 1:
                cout << "approved\n";
                break;
            case 2:
                cout << "declined\n";
                break;
        }
    }
}
