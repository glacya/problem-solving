// BOJ 3473 - Complicated Expressions
// 난이도: Platinum III
// 푼 날짜: 2023-11-29
// https://www.acmicpc.net/problem/3473

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

enum ExprKind {
    Identifier, Add, Sub, Mul, Div, Paren, Temp
};

class Expr {
public:
    ExprKind kind;
    char name;
    Expr *lhs = NULL;
    Expr *rhs = NULL;
    Expr *inner = NULL;
    
    Expr() {}
    
    void identifier(char c) {
        this->kind = Identifier;
        this->name = c;
    }
    
    void add(Expr *lhs, Expr *rhs) {
        this->kind = Add;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void sub(Expr *lhs, Expr *rhs) {
        this->kind = Sub;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void mul(Expr *lhs, Expr *rhs) {
        this->kind = Mul;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void div(Expr *lhs, Expr *rhs) {
        this->kind = Div;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void paren(Expr *inner) {
        this->kind = Paren;
        this->inner = inner;
    }
    
    void temp(char c) {
        this->kind = Temp;
        this->name = c;
    }
};

Expr *parse_expression(string &s, int &index) {
    int n = s.size();
    deque<Expr *> expr_list;
    
    bool loop = true;
    while (index < n && loop) {
        switch (s[index]) {
            case '+':
            case '-':
            case '*':
            case '/': {
                Expr *op_expr = new Expr;
                op_expr->temp(s[index]);
                expr_list.push_back(op_expr);
                break;
            }
            case '(': {
                index++;
                Expr *paren_expr = parse_expression(s, index);
                Expr *cover_expr = new Expr;
                cover_expr->paren(paren_expr);
                expr_list.push_back(cover_expr);
                index--;
                break;
            }
            case ')':
                loop = false;
                break;
            default: {
                Expr *iden_expr = new Expr;
                iden_expr->identifier(s[index]);
                expr_list.push_back(iden_expr);
                break;
            }
        }
        index++;
    }
    
    for (int k = 0; k < 2; k++) {
        deque<Expr *> next_expr;
        while (!expr_list.empty()) {
            Expr *fexpr = expr_list.front();
            expr_list.pop_front();
            
            if (fexpr->kind == Temp) {
                char op = fexpr->name;
                
                if ((k == 0 && (op == '*' || op == '/')) || (k == 1 && (op == '+' || op == '-'))) {
                    Expr *lhs = next_expr.back();
                    Expr *rhs = expr_list.front();
                    
                    Expr *new_expr = new Expr;
                    if (op == '*') {
                        new_expr->mul(lhs, rhs);
                    }
                    else if (op == '/') {
                        new_expr->div(lhs, rhs);
                    }
                    else if (op == '+') {
                        new_expr->add(lhs, rhs);
                    }
                    else {
                        new_expr->sub(lhs, rhs);
                    }
                    
                    next_expr.pop_back();
                    next_expr.push_back(new_expr);
                    
                    delete fexpr;
                    expr_list.pop_front();
                }
                else {
                    next_expr.push_back(fexpr);
                }
            }
            else {
                next_expr.push_back(fexpr);
            }
        }
        expr_list = next_expr;
    }
    Expr *expr = expr_list.front();
    
    return expr;
}

void print_expression(Expr *expr, char op) {
    if (!expr) return;
    
    switch (expr->kind) {
        case Identifier:
            cout << expr->name;
            break;
        case Add:
            print_expression(expr->lhs, '+');
            cout << '+';
            print_expression(expr->rhs, '+');
            break;
        case Sub:
            print_expression(expr->lhs, '+');
            cout << '-';
            print_expression(expr->rhs, '-');
            break;
        case Mul:
            print_expression(expr->lhs, '*');
            cout << '*';
            print_expression(expr->rhs, '*');
            break;
        case Div:
            print_expression(expr->lhs, '*');
            cout << '/';
            print_expression(expr->rhs, '/');
            break;
        case Paren: {
            bool make_paren = true;
            ExprKind kind_inner = expr->inner->kind;
            
            if (kind_inner == Identifier) {
                make_paren = false;
            }
            
            if (op == '*' && (kind_inner != Add && kind_inner != Sub)) {
                make_paren = false;
            }
            
            if (op == '+') {
                make_paren = false;
            }
            
            if (op == '-' && (kind_inner != Add && kind_inner != Sub)) {
                make_paren = false;
            }
            
            if (op == '/' && (kind_inner != Add && kind_inner != Sub && kind_inner != Div && kind_inner != Mul)) {
                make_paren = false;
            }
            
            if (make_paren) {
                cout << "(";
                print_expression(expr->inner, op);
                cout << ")";
            }
            else print_expression(expr->inner, op);
            
            break;
        }
    }
}

void dealloc_expression(Expr *expr) {
    if (!expr) return;
    
    dealloc_expression(expr->lhs);
    dealloc_expression(expr->rhs);
    dealloc_expression(expr->inner);
    
    delete expr;
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        string s;
        cin >> s;
        
        int index = 0;
        Expr *expr = parse_expression(s, index);
        
        print_expression(expr, '+');
        dealloc_expression(expr);
        
        cout << "\n";
    }
}
