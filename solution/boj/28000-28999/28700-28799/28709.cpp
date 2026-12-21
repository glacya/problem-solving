// BOJ 28709 - 와일드카드 괄호 문자열
// 난이도: Gold I
// 푼 날짜: 2023-08-13
// https://www.acmicpc.net/problem/28709

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int T;
    cin >> T;
    
    while (T--) {
        string s;
        cin >> s;
        
        bool failed = false;
        int index = 0;
        int depth = 0;
        int total_depth = 0;
        int total_qmarks = 0;
        while (s[index] != '*' && index < s.size()) {
            switch (s[index]) {
                case '(': {
                    total_depth++;
                    depth++;
                    break;
                }
                case '?': {
                    total_qmarks++;
                    depth++;
                    break;
                }
                case ')': {
                    total_depth--;
                    depth--;
                    
                    if (depth < 0) {
                        failed = true;
                    }
                    break;
                }
            }
            index++;
            
            if (failed) break;
        }
        
        if (failed) {
            cout << "NO\n";
            continue;
        }
        
        index = s.size() - 1;
        depth = 0;
        while (s[index] != '*' && index >= 0) {
            switch (s[index]) {
                case ')':
                case '?': {
                    depth--;
                    break;
                }
                case '(': {
                    depth++;
                    
                    if (depth > 0) {
                        failed = true;
                    }
                    break;
                }
            }
            index--;
            
            if (failed) break;
        }
        
        if (failed) {
            cout << "NO\n";
            continue;
        }
        if (index == -1) {
            // cout << total_qmarks << " " << total_depth << "\n";
            if ((total_qmarks + total_depth) % 2) {
                cout << "NO\n";
                continue;
            }
        }
        
        cout << "YES\n";
    }
    
    return 0;
}
