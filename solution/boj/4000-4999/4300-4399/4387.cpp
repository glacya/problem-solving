// BOJ 4387 - Language Cardinality
// 난이도: Gold III
// 푼 날짜: 2023-12-03
// https://www.acmicpc.net/problem/4387

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    string s;
    cin >> s;
    set<string> str_set;
    vector<pair<pair<string, string>, bool>> rules;
    
    s = s.substr(1, s.size() - 2);
    
    str_set.insert(s);
    
    while (!cin.eof()) {
        string repl;
        cin >> repl;
        
        int m = repl.size();
        int si = repl.find_first_of('-');
        
        if (si == string::npos) break;
        string lhs = repl.substr(0, si);
        string rhs = repl.substr(si + 2);
        
        lhs = lhs.substr(1, lhs.size() - 2);
        rhs = rhs.substr(1, rhs.size() - 2);
        
        // cout << "Adding mapping.. " << lhs << ", " << rhs << "\n";
        rules.push_back({{lhs, rhs}, rhs != lhs && rhs.find(lhs) != string::npos});
    }
    
    queue<string> q;
    q.push(s);
    
    while (!q.empty() && str_set.size() <= 1001) {
        string f = q.front();
        q.pop();
        
        // cout << "Found string: " << f << "\n";
        
        for (auto &px: rules) {
            auto p = px.first;
            size_t ps = p.first.size();
            size_t i = f.find(p.first);
            while (i != string::npos && str_set.size() <= 1001) {
                if (px.second) {
                    cout << "Too many.";
                    return 0;
                }
                
                string next = f;
                next.replace(i, ps, p.second);
                
                if (str_set.find(next) == str_set.end()) {
                    // cout << "  By rule " << p.first << " -> " << p.second << ", add " << next << "\n";
                    str_set.insert(next);
                    q.push(next);
                }
                
                i = f.find(p.first, i + 1);
            }
        }
    }
    
    if (str_set.size() > 1000) {
        cout << "Too many.";
    }
    else cout << str_set.size();
}
