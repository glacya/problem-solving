// BOJ 22858 - 원상 복구 (small)
// 난이도: Silver III
// 푼 날짜: 2023-10-14
// https://www.acmicpc.net/problem/22858

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    int n;
    ll k;
    cin >> n >> k;
    
    vector<int> s(n + 1);
    vector<int> d(n + 1);
    vector<int> mapping(n + 1);
    vector<int> init(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> d[i];
    }
    
    vector<int> visited(n + 1);
    for (int i = 1; i <= n; i++) {
        if (visited[i] == 0) {
            int v = i;
            ll period = 0;
            while (visited[v] == 0) {
                visited[v] = i;
                v = d[v];
                period++;
            }
            
            ll step = k % period;
            // cout << "Set " << i << " has period of " << period << "\n";
            
            int vp = i;
            int op = i;
            for (int j = 0; j < step; j++) {
                vp = d[vp];
            }
            
            for (int j = 0; j < period; j++) {
                // cout << "Mapping: " << op << "->" << vp << "\n";
                mapping[op] = vp;
                vp = d[vp];
                op = d[op];
            }
        }
    }
    
    for (int i = 1; i <= n; i++) {
        init[mapping[i]] = s[i];
    }
    
    for (int i = 1; i <= n; i++) {
        cout << init[i] << " ";
    }
}
