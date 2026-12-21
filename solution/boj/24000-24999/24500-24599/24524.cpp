// BOJ 24524 - 아름다운 문자열
// 난이도: Gold V
// 푼 날짜: 2023-09-19
// https://www.acmicpc.net/problem/24524

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    string s;
    string t;
    
    cin >> s >> t;
    
    int sn = s.size();
    int tn = t.size();
    
    vector<queue<int>> pos(26);
    
    for (int i = 0; i < sn; i++) {
        pos[s[i] - 'a'].push(i);
    }
    
    int cnt = 0;
    while (1) {
        int prev_pos = -1;
        for (char c: t) {
            while (!pos[c - 'a'].empty() && pos[c - 'a'].front() < prev_pos) {
                pos[c - 'a'].pop();
            }
            
            if (pos[c - 'a'].empty()) {
                cout << cnt;
                return 0;
            }
            
            prev_pos = pos[c - 'a'].front();
            pos[c - 'a'].pop();
        }
        cnt++;
    }
}
