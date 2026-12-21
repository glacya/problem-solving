// BOJ 29160 - 나의 FIFA 팀 가치는?
// 난이도: Silver II
// 푼 날짜: 2023-09-02
// https://www.acmicpc.net/problem/29160

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1000000007;


int main() {
    fastio;
    
    int n, k;
    cin >> n >> k;
    
    vector<priority_queue<int>> values(11);
    vector<int> selection(11);
    
    for (int i = 0; i < n; i++) {
        int p, w;
        cin >> p >> w;
        
        values[p - 1].push(w);
    }
    
    for (int i = 0; i < 11; i++) {
        if (values[i].empty()) continue;
        
        int t = values[i].top();
        selection[i] = t;
        
        values[i].pop();
    }
    
    while (k--) {
        for (int i = 0; i < 11; i++) {
            selection[i] = max(0, selection[i] - 1);
            
            if (values[i].empty()) continue;
            
            int nt = values[i].top();
            
            if (selection[i] < nt) {
                values[i].pop();
                values[i].push(selection[i]);
                selection[i] = nt;
            }
        }
    }
    
    int vsum = 0;
    for (int i = 0; i < 11; i++) {
        vsum += selection[i];
    }
    cout << vsum;
}
