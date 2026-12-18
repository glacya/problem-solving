// BOJ 16133 - 공학용 계산기 (Calculator)
// 난이도: Platinum II
// 푼 날짜: 2023-10-03
// https://www.acmicpc.net/problem/16133

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

class Expr {
public:
    string str = "_";
    ll value = -1;
    int kind = 0;
    
    Expr() {}
    Expr(string s) { 
        this->str = s; 
        this->kind = 0;
    }
    Expr(ll v) { 
        this->value = v; 
        this->kind = 1;
    }
};

Expr evaluate(string s) {
    int mode = 0;
    int index = 0;
    int n = s.size();
    
    // cout << "evaluate(" << s << ")\n";
    
    int depth = 0;
    int paren_start = 0;
    
    vector<Expr> exprs;
    
    while (index < n) {
        if (mode == 2) {
            if (s[index] == '(') depth++;
            else if (s[index] == ')') {
                if (--depth == 0) {
                    exprs.push_back(evaluate(s.substr(paren_start, index - paren_start)));
                    paren_start = 0;
                    mode = 0;
                }
            }
            
            index++;
            continue;
        }
        else if (mode == 1) {
            if (s[index] >= '0' && s[index] <= '9') {
                ll v = exprs.back().value;
                v = v * 10 + (ll) (s[index] - '0');
                exprs.back().value = v;
                
                index++;
                continue;
            }
        }
        
        mode = 0;
        
        switch (s[index]) {
            case '(': {
                depth++;
                mode = 2;
                paren_start = index + 1;
                break;
            }
            case '+': {
                exprs.push_back(Expr("+"));
                break;
            }
            case '-': {
                exprs.push_back(Expr("-"));
                break;
            }
            case '*': {
                exprs.push_back(Expr("*"));
                break;
            }
            case '/': {
                exprs.push_back(Expr("/"));
                break;
            }
            case '#': {
                exprs.push_back(Expr("#"));
                break;
            }
            case '^': {
                exprs.push_back(Expr("^"));
                break;
            }
            default: {
                mode = 1;
                exprs.push_back(Expr((ll) s[index] - '0'));
                break;
            }
        }
        index++;
    }
    
    // Square root
    index = (int) exprs.size() - 1;
    while (index >= 0) {
        if (exprs[index].str == "#") {
            Expr &term = exprs[index + 1];
            term.value = (ll) sqrtl((long double) term.value);
            exprs.erase(exprs.begin() + index);
        }
        index--;
    }
    
    // Power
    index = (int) exprs.size() - 3;
    while (index >= 0) {
        if (exprs[index + 1].str == "^") {
            Expr &lhs = exprs[index];
            Expr rhs = exprs[index + 2];
            
            ll v = lhs.value;
            ll res = 1;
            ll p = rhs.value;
            
            while (p) {
                if (p % 2) res *= v;
                v *= v;
                p /= 2;
            }
            
            lhs.value = res;
            exprs.erase(exprs.begin() + index + 2);
            exprs.erase(exprs.begin() + index + 1);
        }
        index--;
    }
    
    vector<vector<string>> op_str = {{"*", "/"}, {"+", "-"}};
    
    for (int op = 0; op < 2; op++) {
        index = 0;
        while (index < exprs.size()) {
            if (exprs[index].str == op_str[op][0] || exprs[index].str == op_str[op][1]) {
                Expr &lhs = exprs[index - 1];
                Expr rhs = exprs[index + 1];
                
                switch (exprs[index].str[0]) {
                    case '*': {
                        lhs.value = lhs.value * rhs.value;
                        break;
                    }
                    case '/': {
                        lhs.value = lhs.value / rhs.value;
                        break;
                    }
                    case '+': {
                        lhs.value = lhs.value + rhs.value;
                        break;
                    }
                    case '-': {
                        lhs.value = lhs.value - rhs.value;
                        break;
                    }
                }
                
                exprs.erase(exprs.begin() + index + 1);
                exprs.erase(exprs.begin() + index);
            }
            else index++;
        }
    }
    
    return exprs[0];
}

int main() {
    string s;
    cin >> s;
    
    Expr expr = evaluate(s.substr(0, s.size() - 1));
    
    cout << expr.value;
}
