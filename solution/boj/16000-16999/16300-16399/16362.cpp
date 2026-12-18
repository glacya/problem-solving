// BOJ 16362 - 괄호
// 난이도: Gold I
// 푼 날짜: 2023-12-02
// https://www.acmicpc.net/problem/16362

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

bool is_op(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
            return true;
    }
    
    return false;
}

int main() {
    fastio;
    
    string s;
    getline(cin, s);
    
    int n = s.size();
    stack<char> st;
    // stack<char> st2;
    
    bool improper = false;
    int depth = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == ' ') continue;
        
        if (st.empty()) {
            if (s[i] == ')') {
                cout << "error";
                return 0;
            }
            
            if (s[i] == '(') depth++;
            
            st.push(s[i]);
            continue;
        }
        
        if (is_op(s[i])) {
            if (is_op(st.top()) || st.top() == '(') {
                cout << "error";
                return 0;
            }
            
            st.push(s[i]);
        }
        else if (s[i] >= 'a' && s[i] <= 'z') {
            char pc = st.top();
            
            if ((pc >= 'a' && pc <= 'z') || st.top() == ')') {
                cout << "error";
                return 0;
            }
            
            st.push(s[i]);
        }
        else if (s[i] == '(') {
            if (!is_op(st.top()) && st.top() != '(') {
                cout << "error";
                return 0;
            }
            st.push(s[i]);
            
            depth++;
        }
        else if (s[i] == ')') {
            depth--;
            
            if (depth < 0 || st.top() == '(') {
                cout << "error";
                return 0;
            }
            
            int local_depth = 1;
            int op_count = 0;
            while (local_depth > 0) {
                char c = st.top();
                
                if (c == ')') local_depth++;
                else if (c == '(') local_depth--;
                else if (is_op(c)) op_count++;
                
                st.pop();
            }
            
            if (op_count != 1) {
                improper = true;
            }
            
            st.push('(');
            st.push(')');
        }
    }
    
    if (depth != 0) {
        cout << "error";
        return 0;
    }
    
    if (improper) {
        cout << "improper";
        return 0;
    }
    
    if (st.size() == 1) {
        if (is_op(st.top())) {
            cout << "improper";
        }
        else {
            cout << "proper";
        }
        return 0;
    }
    else if (st.empty()) {
        cout << "proper";
        return 0;
    }
    else {
        if (is_op(st.top())) {
            cout << "error";
            return 0;
        }
        
        int opc = 0;
        while (!st.empty()) {
            if (is_op(st.top())) opc++;
            
            st.pop();
        }
        
        if (opc == 1) {
            cout << "proper";
        }
        else {
            cout << "improper";
        }
    }
}
