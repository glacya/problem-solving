// BOJ 22448 - Unordered Operators
// 난이도: Gold I
// 푼 날짜: 2023-10-31
// https://www.acmicpc.net/problem/22448

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Expr {
public:
    list<Expr> inner;
    char op = ' ';
    ll operand = 0;
    
    Expr() {}
};

list<Expr> parse_expr(string &expr_str, int &index) {
    list<Expr> expr_list;
    
    bool is_number = false;
    ll num_value = 0;
    while (index < expr_str.size()) {
        if (expr_str[index] < '0' || expr_str[index] > '9')
            is_number = false;
        
        switch (expr_str[index]) {
            case '(': {
                Expr ex;
                index++;
                ex.inner = parse_expr(expr_str, index);
                
                expr_list.push_back(ex);
                break;
            }
            case ')': {
                return expr_list;
            }
            case '+':
            case '-':
            case '*': {
                Expr ex;
                ex.op = expr_str[index];
                expr_list.push_back(ex);
                break;
            }
            default: {
                if (is_number) {
                    expr_list.back().operand *= 10;
                    expr_list.back().operand += (ll) (expr_str[index] - '0');
                }
                else {
                    is_number = true;
                    Expr ex;
                    ex.operand = (ll) (expr_str[index] - '0');
                    expr_list.push_back(ex);
                }
                break;
            }
        }
        index++;
    }
    
    return expr_list;
}

ll eval_expr(list<Expr> &expr_list, vector<string> &precedence) {
    // Evaluate by precedence.
    for (auto it = expr_list.begin(); it != expr_list.end(); it++) {
        if (!it->inner.empty()) {
            ll eval_result = eval_expr(it->inner, precedence);
            
            it->inner.clear();
            assert(it->inner.empty());
            
            it->operand = eval_result;
        }
    }
    
    for (string prec: precedence) {
        for (auto it = expr_list.begin(); it != expr_list.end(); it++) {
            if (prec.find(it->op) != string::npos) {
                auto prev_it = it;
                auto next_it = it;
                prev_it--;
                next_it++;
                
                if (it->op == '+') {
                    prev_it->operand += next_it->operand;
                }
                else if (it->op == '-') {
                    prev_it->operand -= next_it->operand;
                }
                else {
                    prev_it->operand *= next_it->operand;
                }
                
                it = expr_list.erase(it);
                it = expr_list.erase(it);
                it--;
            }
        }
    }
    
    return expr_list.front().operand;
}

int main() {
    fastio;
    
    string expr_str;
    cin >> expr_str;
    
    int index = 0;
    list<Expr> expr_list = parse_expr(expr_str, index);
    
    vector<vector<string>> precedence = {
        {"+-*"},
        {"+-", "*"},
        {"+*", "-"},
        {"*-", "+"},
        {"+", "-*"},
        {"-", "+*"},
        {"*", "+-"},
        {"+", "-", "*"},
        {"+", "*", "-"},
        {"-", "+", "*"},
        {"-", "*", "+"},
        {"*", "+", "-"},
        {"*", "-", "+"}
    };
    
    ll max_value = LLONG_MIN;
    for (auto prec: precedence) {
        list<Expr> test_list(expr_list);
        max_value = max(max_value, eval_expr(test_list, prec));
    }
    
    cout << max_value;
}
