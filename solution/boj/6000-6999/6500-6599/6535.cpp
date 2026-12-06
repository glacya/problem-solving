// BOJ 6535 - Boolean Logic
// 난이도: Platinum II
// 푼 날짜: 2023-10-16
// https://www.acmicpc.net/problem/6535

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

enum PropKind {
    Symbol,
    Neg,
    And,
    Or,
    Imply,
    Xor
};

class Prop {
public:
    PropKind kind;
    int print_pos;
    char symbol;
    Prop *lhs = NULL;
    Prop *rhs = NULL;
    string temp_str;
    
    void Psym(char s, int pos) {
        this->kind = Symbol;
        this->print_pos = pos;
        this->symbol = s;
    }
    
    void Pneg(Prop *lhs, int pos) {
        this->kind = Neg;
        this->print_pos = pos;
        this->lhs = lhs;
    }
    
    void Pand(Prop *lhs, Prop *rhs, int pos) {
        this->kind = And;
        this->print_pos = pos;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void Por(Prop *lhs, Prop *rhs, int pos) {
        this->kind = Or;
        this->print_pos = pos;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void Pimply(Prop *lhs, Prop *rhs, int pos) {
        this->kind = Imply;
        this->print_pos = pos;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void Pxor(Prop *lhs, Prop *rhs, int pos) {
        this->kind = Xor;
        this->print_pos = pos;
        this->lhs = lhs;
        this->rhs = rhs;
    }
};

void dealloc_prop(Prop *prop) {
    if (!prop) return;
    
    dealloc_prop(prop->lhs);
    dealloc_prop(prop->rhs);
    
    delete prop;
}

Prop *parse_prop(string &line, int &index) {
    vector<Prop *> props;
    
    int flag = index;
    int n = line.size();
    // 0: neg, 1: and, 2: or, 3: imply, 4: xor(equiv)
    int oper = -1;
    int oper_print_pos = -1;
    while (index < n) {
        switch (line[index]) {
            case '(': {
                index++;
                props.push_back(parse_prop(line, index));
                break;
            }
            case ')': {
                Prop *end_prop = new Prop;
                
                switch (oper) {
                    case 0:
                        end_prop->Pneg(props[0], oper_print_pos);
                        break;
                    case 1:
                        end_prop->Pand(props[0], props[1], oper_print_pos);
                        break;
                    case 2:
                        end_prop->Por(props[0], props[1], oper_print_pos);
                        break;
                    case 3:
                        end_prop->Pimply(props[0], props[1], oper_print_pos);
                        break;
                    case 4:
                        end_prop->Pxor(props[0], props[1], oper_print_pos);
                        break;
                }
                
                return end_prop;
            }
            case '!': {
                oper = 0;
                oper_print_pos = index;
                break;
            }
            case '-': {
                if (oper < 0) oper = 3;
                else {
                    oper_print_pos = index;
                }
                break;
            }
            case '<': {
                oper = 4;
                break;
            }
            case '>': {
                break;
            }
            case '|': {
                oper = 2;
                oper_print_pos = index;
                break;
            }
            case '&': {
                oper = 1;
                oper_print_pos = index;
                break;
            }
            default: {
                if (line[index] >= 'a' && line[index] <= 'z') {
                    Prop *symbol_prop = new Prop;
                    symbol_prop->Psym(line[index], index);
                    props.push_back(symbol_prop);
                }
            }
        }
        index++;
    }
    
    return props[0];
}

int evaluate_prop(vector<int> &symbol_table, Prop *prop, string &ans) {
    if (!prop) return 0;
    
    int pos = prop->print_pos;
    switch (prop->kind) {
        case Symbol: {
            int res = symbol_table[prop->symbol - 'a'];
            ans[pos] = res + '0';
            return res;
        }
        case Neg: {
            int operand_eval = evaluate_prop(symbol_table, prop->lhs, ans);
            ans[pos] = (1 - operand_eval) + '0';
            
            return 1 - operand_eval;
        }
        case And: {
            int lhs_eval = evaluate_prop(symbol_table, prop->lhs, ans);
            int rhs_eval = evaluate_prop(symbol_table, prop->rhs, ans);
            int res = lhs_eval & rhs_eval;
            
            ans[pos] = res + '0';
            return res;
        }
        case Or: {
            int lhs_eval = evaluate_prop(symbol_table, prop->lhs, ans);
            int rhs_eval = evaluate_prop(symbol_table, prop->rhs, ans);
            int res = lhs_eval | rhs_eval;
            
            ans[pos] = res + '0';
            return res;
        }
        case Imply: {
            int lhs_eval = evaluate_prop(symbol_table, prop->lhs, ans);
            int rhs_eval = evaluate_prop(symbol_table, prop->rhs, ans);
            int res = (lhs_eval == 1 && rhs_eval == 0) ? 0 : 1;
            
            ans[pos] = res + '0';
            return res;
        }
        case Xor: {
            int lhs_eval = evaluate_prop(symbol_table, prop->lhs, ans);
            int rhs_eval = evaluate_prop(symbol_table, prop->rhs, ans);
            int res = 1 - (lhs_eval ^ rhs_eval);
            
            ans[pos] = res + '0';
            return res;
        }
    }
    return -1;
}

void backtrack(vector<int> &symbol_table, Prop *prop, int index, int end, int slen) {
    if (index > end) {
        string es(slen, ' ');
        
        evaluate_prop(symbol_table, prop, es);
        cout << es << "\n";
        return;
    }
    
    if (symbol_table[index] < 0) {
        backtrack(symbol_table, prop, index + 1, end, slen);
    }
    else {
        for (int i = 0; i < 2; i++) {
            symbol_table[index] = i;
            backtrack(symbol_table, prop, index + 1, end, slen);
        }
        symbol_table[index] = 0;
    }
}

int main() {
    fastio;
    
    string line;
    
    while (getline(cin, line)) {
        set<char> symbols;
        
        for (char c: line) {
            if (c >= 'a' && c <= 'z') symbols.insert(c);
        }
        cout << line << "\n";
        
        int index = 0;
        Prop *parsed_proposition = parse_prop(line, index);
        
        vector<int> symbol_table(26);
        
        int li = 0;
        for (int i = 0; i < 26; i++) {
            char c = (char) i + 'a';
            
            if (symbols.find(c) == symbols.end()) {
                symbol_table[i] = -1;
            }
            else li = i;
        }
        
        int cs = symbols.size();
        backtrack(symbol_table, parsed_proposition, 0, li, (int) line.size());
        
        dealloc_prop(parsed_proposition);
        
        cout << "\n";
    }
}
