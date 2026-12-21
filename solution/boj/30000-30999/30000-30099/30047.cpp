// BOJ 30047 - 함수 문자열
// 난이도: Silver I
// 푼 날짜: 2023-09-22
// https://www.acmicpc.net/problem/30047

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

// {Value, Next index of string to evaluate}
pair<int, int> parse(string &s, int index) {
    switch (s[index]) {
        case 'f': {
            pair<int, int> t1 = parse(s, index + 1);
            
            if (t1.first == -1 || t1.second == s.size()) {
                return make_pair(-1, -1);
            }
            
            pair<int, int> t2 = parse(s, t1.second);
            
            if (t2.first == -1) return make_pair(-1, -1);
            else return make_pair(min(t1.first, t2.first), t2.second);
        }
        case 'g': {
            pair<int, int> t = parse(s, index + 1);
            
            if (t.first == -1) return make_pair(-1, -1);
            else return make_pair(t.first + 1, t.second);
        }
        case 'x': {
            return make_pair(0, index + 1);
        }
    }
    
    return make_pair(-1, -1);
}

int main() {
    fastio;
    
    string s;
    cin >> s;
    
    pair<int, int> evaluated = parse(s, 0);
    if (evaluated.first == -1 || evaluated.second != s.size()) {
        cout << -1;
    }
    else {
        cout << evaluated.first;
    }
    
    return 0;
}
