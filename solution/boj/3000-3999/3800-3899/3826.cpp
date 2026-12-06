// BOJ 3826 - 스타일리시
// 난이도: Gold IV
// 푼 날짜: 2023-10-18
// https://www.acmicpc.net/problem/3826

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        int p, q;
        cin >> p >> q;
        
        if (p == 0) break;
        
        // cout << "============\n";
        vector<vector<ll>> equation;
        
        vector<ll> parens(4);
        for (int i = 0; i < p; i++) {
            string s;
            cin >> s;
            
            ll index = 0;
            while (index < s.size() && s[index] == '.') {
                index++;
            }
            parens[3] = index;
            
            equation.push_back(parens);
            
            while (index < s.size()) {
                switch (s[index]) {
                    case '(':
                        parens[0]++;
                        break;
                    case ')':
                        parens[0]--;
                        break;
                    case '{':
                        parens[1]++;
                        break;
                    case '}':
                        parens[1]--;
                        break;
                    case '[':
                        parens[2]++;
                        break;
                    case ']':
                        parens[2]--;
                        break;
                }
                
                index++;
            }
        }
        
        // for (auto v: equation) {
        //     for (auto x: v) {
        //         cout << x << " ";
        //     }
        //     cout << "\n";
        // }
        
        // cout << "Collecting possible entries:\n";
        set<ll> ns;
        for (ll r = 1; r <= 20; r++) {
            for (ll c = 1; c <= 20; c++) {
                for (ll s = 1; s <= 20; s++) {
                    bool succ = true;
                    for (auto v: equation) {
                        if (r * v[0] + c * v[1] + s * v[2] != v[3]) {
                            succ = false;
                            break;
                        }
                    }
                    
                    if (succ) {
                        // cout << r << ", " << c << ", " << s << "\n";
                        ns.insert(r * 21 * 21 + c * 21 + s);
                    }
                }
            }
        }
        
        parens = {0, 0, 0};
        for (int i = 0; i < q; i++) {
            string s;
            cin >> s;
            
            set<ll> col;
            for (ll x: ns) {
                ll d0 = x / 21 / 21;
                ll d1 = (x / 21) % 21;
                ll d2 = x % 21;
                
                col.insert(d0 * parens[0] + d1 * parens[1] + d2 * parens[2]);
            }
            
            if (col.size() == 1) {
                cout << *col.begin() << " ";
            }
            else {
                cout << "-1 ";
            }
            
            ll index = 0;
            while (index < s.size()) {
                switch (s[index]) {
                    case '(':
                        parens[0]++;
                        break;
                    case ')':
                        parens[0]--;
                        break;
                    case '{':
                        parens[1]++;
                        break;
                    case '}':
                        parens[1]--;
                        break;
                    case '[':
                        parens[2]++;
                        break;
                    case ']':
                        parens[2]--;
                        break;
                }
                index++;
            }
        }
        cout << "\n";
    }
}
