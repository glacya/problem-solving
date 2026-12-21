// BOJ 22859 - HTML 파싱
// 난이도: Gold III
// 푼 날짜: 2023-10-07
// https://www.acmicpc.net/problem/22859

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

void parse_div(const string &html, size_t start, size_t end) {
    size_t p_index = start;
    while (1) {
        p_index = html.find("<p>", p_index);
        
        if (p_index > end) break;
        
        string para;
        size_t end_index = html.find("</p>", p_index);
        
        bool in_tag = false;
        p_index += 3;
        for (size_t i = p_index; i < end_index; i++) {
            if (html[i] == '<') in_tag = true;
            else if (html[i] == '>') in_tag = false;
            else if (!in_tag) {
                if (!(html[i] == ' ' && !para.empty() && para.back() == ' '))
                    para += html[i];
            }
        }
        
        while (html[p_index] == ' ') p_index++;
        while (html[end_index - 1] == ' ') end_index--;
        
        cout << para << "\n";
    }
}

void parse_html(const string &html) {
    size_t div_index = 0;
    while (1) {
        div_index = html.find("<div", div_index);
        if (div_index == string::npos) break;
        
        div_index = html.find("title", div_index);
        
        while (html[div_index] != '"') div_index++;
        div_index++;
        
        string title;
        
        while (html[div_index] != '"') {
            title += html[div_index++];
        }
        div_index++;
        
        cout << "title : " << title << "\n";
        
        size_t end_index = html.find("</div>", div_index);
        parse_div(html, div_index, end_index);
        
        div_index = end_index;
    }
}

int main() {
    fastio;
    
    string html;
    getline(cin, html);
    
    parse_html(html);
}
