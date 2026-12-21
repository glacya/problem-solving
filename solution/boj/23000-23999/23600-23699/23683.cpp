// BOJ 23683 - $K$ Integers
// 난이도: Platinum V
// 푼 날짜: 2023-12-13
// https://www.acmicpc.net/problem/23683

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    string s;
    cin >> s;
    
    vector<queue<int>> cs(26);
    
    for (int i = 0; i < s.size(); i++) {
        cs[s[i] - 'a'].push(i);
    }
    
    int k;
    cin >> k;
    
    vector<pair<int, char>> fixed(k);
    vector<string> blocks(k);
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        
        fixed[i] = {x - 1, s[x - 1]};
    }
    
    int li = -1;
    for (int f = 0; f < k; f++) {
        auto [qi, qc] = fixed[f];
        bool ok = true;
        while (ok) {
            ok = false;
            for (int i = 0; i <= (qc - 'a'); i++) {
                while (!cs[i].empty() && cs[i].front() <= li) {
                    cs[i].pop();
                }
                if (!cs[i].empty() && cs[i].front() < qi && cs[i].front() > li) {
                    blocks[f] += (char) (i + 'a');
                    ok = true;
                    li = cs[i].front();
                    cs[i].pop();
                    break;
                }
            }
        }
        li = qi;
        blocks[f] += qc;
    }
    
    // for (int i = 0; i < k; i++) {
    //     cout << "Block " << i << ": " << blocks[i] << "\n";
    // }
    
    vector<bool> inc_eq(k);
    char prev = 0;
    for (int i = k - 1; i >= 0; i--) {
        if (blocks[i].back() > prev) inc_eq[i] = false;
        else if (blocks[i].back() == prev) {
            inc_eq[i] = inc_eq[i + 1];
            
            if (!inc_eq[i] && blocks[i + 1].front() != blocks[i + 1].back()) inc_eq[i] = true;
        }
        else inc_eq[i] = true;
        
        prev = blocks[i].front();
    }
    
    for (int i = 0; i < k; i++) {
        // cout << "Block " << i << ": ";
        if (!inc_eq[i]) {
            // cout << "Excluding equal chars\n";
            for (char c: blocks[i]) {
                if (c != blocks[i].back()) cout << c;
            }
            cout << blocks[i].back();
        }
        else {
            // cout << "Oh yeah\n";
            cout << blocks[i];
        }
    }
}
