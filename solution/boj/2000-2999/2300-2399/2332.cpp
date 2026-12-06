// BOJ 2332 - 전화번호
// 난이도: Gold IV
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/2332

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int main() {
    fastio;
    
    string tel;
    cin >> tel;
    
    int n;
    cin >> n;
    
    map<char, char> num = {
        {'i', '1'},
        {'j', '1'},
        {'a', '2'},
        {'b', '2'},
        {'c', '2'},
        {'d', '3'},
        {'e', '3'},
        {'f', '3'},
        {'g', '4'},
        {'h', '4'},
        {'k', '5'},
        {'l', '5'},
        {'m', '6'},
        {'n', '6'},
        {'o', '0'},
        {'p', '7'},
        {'z', '0'},
        {'q', '0'},
        {'r', '7'},
        {'s', '7'},
        {'t', '8'},
        {'u', '8'},
        {'v', '8'},
        {'w', '9'},
        {'x', '9'},
        {'y', '9'}
    };
    
    map<string, string> origin;
    set<string> numbers;
    vector<int> prev(tel.size() + 1, -1);
    
    queue<pair<string, int>> q;
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        
        string cip;
        
        bool imp = false;
        for (char c: s) {
            if (num.find(c) == num.end()) {
                imp = true;
                break;
            }
            cip += num[c];
        }
        
        if (imp) continue;
        
        origin[cip] = s;
        numbers.insert(cip);
    }
    
    string em;
    q.push(make_pair(em, 0));
    bool success = false;
    while (!q.empty() && !success) {
        auto x = q.front();
        q.pop();
        
        string s = x.first;
        int d = x.second;
        
        string sub_left = tel.substr(s.size(), 1);
        
        auto it = lower_bound(numbers.begin(), numbers.end(), sub_left);
        
        while (it != numbers.end() && (*it)[0] == sub_left[0]) {
            string now = (*it);
            int sn = s.size() + now.size();
            if (prev[sn] < 0 && tel.substr(s.size(), now.size()) == now) {
                prev[sn] = s.size();
                if (sn == tel.size()) {
                    success = true;
                    break;
                }
                
                q.push(make_pair(s + now, d + 1));
            }
            
            it++;
        }
    }
    
    if (success) {
        int p = tel.size();
        int ending = tel.size();
        stack<string> ans;
        while (prev[p] >= 0) {
            ans.push(tel.substr(prev[p], ending - prev[p]));
            ending = prev[p];
            p = prev[p];
        }
        cout << ans.size() << "\n";
        
        while (!ans.empty()) {
            cout << origin[ans.top()] << "\n";
            ans.pop();
        }
    }
    else {
        cout << "0\nNo solution.\n";
    }
    
    return 0;
}
