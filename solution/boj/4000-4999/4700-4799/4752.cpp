// BOJ 4752 - HTML 에디터
// 난이도: Gold I
// 푼 날짜: 2023-10-07
// https://www.acmicpc.net/problem/4752

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        int b, e;
        string html;
        
        cin >> b >> e;
        
        if (b == -1 && e == -1) break;
        
        cin.get();
        getline(cin, html);
        
        // cout << "\nParse HTML: " << html << "\n";
        
        size_t tag_index = -1;
        stack<string> st_b;
        stack<string> st_e;
        while (1) {
            tag_index = html.find("<", tag_index + 1);
            if (tag_index < e) {
                if (html[tag_index + 1] == '/') {
                    if (tag_index < b)
                        st_b.pop();
                    
                    st_e.pop();
                }
                else {
                    size_t tag_start = tag_index;
                    while (html[tag_index] != '>') tag_index++;
                    
                    string tag = html.substr(tag_start, tag_index - tag_start + 1);
                    string cltag = string("</") + tag.substr(1, tag.size() - 2) + string(">");
                    st_e.push(cltag);
                    
                    if (tag_index < b) st_b.push(tag);
                }
            }
            else break;
        }
        
        string sliced = html.substr(b, e - b);
        
        // cout << "Stack_Begin:\n";
        while (!st_b.empty()) {
            // cout << st_b.top() << "\n";
            sliced = st_b.top() + sliced;
            st_b.pop();
        }
        
        // cout << "Stack_End:\n";
        while (!st_e.empty()) {
            // cout << st_e.top() << "\n";
            sliced = sliced + st_e.top();
            st_e.pop();
        }
        // cout << "Final result:\n";
        
        cout << sliced << "\n";
    }
}
