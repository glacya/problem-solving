// BOJ 4817 - 괄호
// 난이도: Gold I
// 푼 날짜: 2023-12-09
// https://www.acmicpc.net/problem/4817

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

enum Kind { Symbol, Paren, Add, Mul, Temp};

class Expr {
public:
    char c;
    Kind kind;
    Expr *lhs = NULL;
    Expr *rhs = NULL;
    Expr *inner = NULL;
    
    Expr() {}
    
    void symbol(char x) {
        this->kind = Symbol;
        this->c = x;
    }
    
    void paren(Expr *inner) {
        this->kind = Paren;
        this->inner = inner;
    }
    
    void add(Expr *lhs, Expr *rhs) {
        this->kind = Add;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void mul(Expr *lhs, Expr *rhs) {
        this->kind = Mul;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void temp(char c) {
        this->kind = Temp;
        this->c = c;
    }
    
    void dealloc() {
        if (this->inner) this->inner->dealloc();
        if (this->lhs) this->lhs->dealloc();
        if (this->rhs) this->rhs->dealloc();
        
        delete this;
    }
    
    void debug() {
        switch (this->kind) {
            case Symbol:
                cout << "Symbol(" << this->c << ")";
                break;
            case Paren:
                cout << "Paren(";
                this->inner->debug();
                cout << ")";
                break;
            case Add:
                cout << "Add(";
                this->lhs->debug();
                cout << ", ";
                this->rhs->debug();
                cout << ")";
                break;
            case Mul:
                cout << "Mul(";
                this->lhs->debug();
                cout << ", ";
                this->rhs->debug();
                cout << ")";
                break;
            case Temp:
                cout << "Temp(" << this->c << ")";
                break;
            default:
                cout << "Should not exist";
                break;
        }
    }
    
    void print(char op) {
        switch (this->kind) {
            case Symbol:
                cout << this->c;
                break;
            case Paren:
                if (op == '*' && this->inner->kind == Add) {
                    cout << "(";
                    this->inner->print(op);
                    cout << ")";
                }
                else this->inner->print(op);
                
                break;
            case Add:
                this->lhs->print('+');
                cout << '+';
                this->rhs->print('+');
                break;
            case Mul: {
                this->lhs->print('*');
                this->rhs->print('*');
            }
            default:
                break;
        }
    }
};

Expr *parse_expr(string &s, int &index) {
    int n = s.size();
    deque<Expr *> dq;
    
    while (index < n) {
        char c = s[index];
        
        if (c >= 'a' && c <= 'z') {
            if (!dq.empty()) {
                if (dq.back()->kind == Symbol || dq.back()->kind == Paren) {
                    Expr *texpr = new Expr;
                    texpr->temp('*');
                    dq.push_back(texpr);
                }
            }
            
            Expr *symbol_expr = new Expr;
            symbol_expr->symbol(c);
            
            dq.push_back(symbol_expr);
        }
        else if (c == '(') {
            if (!dq.empty()) {
                if (dq.back()->kind == Symbol || dq.back()->kind == Paren) {
                    Expr *texpr = new Expr;
                    texpr->temp('*');
                    dq.push_back(texpr);
                }
            }
            
            index++;
            Expr *inner_expr = parse_expr(s, index);
            Expr *paren_expr = new Expr;
            paren_expr->paren(inner_expr);
            
            dq.push_back(paren_expr);
        }
        else if (c == ')') {
            break;
        }
        else if (c == '+') {
            Expr *texpr = new Expr;
            texpr->temp('+');
            
            dq.push_back(texpr);
        }
        
        index++;
    }
    
    deque<Expr *> dq2;
    
    for (int i = 0; i < 2; i++) {
        while (!dq.empty()) {
            Expr *expr = dq.front();
            dq.pop_front();
            
            if (expr->kind == Temp && (i == 0 && expr->c == '*' || i == 1 && expr->c == '+')) {
                Expr *lhs = dq2.back();
                Expr *rhs = dq.front();
                Expr *nexpr = new Expr;
                
                if (i == 0 && expr->c == '*') {
                    nexpr->mul(lhs, rhs);
                }
                else if (i == 1 && expr->c == '+') {
                    nexpr->add(lhs, rhs);
                }
                dq2.pop_back();
                dq.pop_front();
                
                dq2.push_back(nexpr);
                
                expr->dealloc();
            }
            else {
                dq2.push_back(expr);
            }
        }
        
        while (!dq2.empty()) {
            dq.push_back(dq2.front());
            dq2.pop_front();
        }
    }
    
    return dq.front();
}

int main() {
    fastio;
    
    string s;
    while (cin >> s) {
        int index = 0;
        Expr *expr = parse_expr(s, index);
        
        // expr->debug();
        // cout << "\n";
        expr->print('+');
        expr->dealloc();
        cout << "\n";
    }
}
