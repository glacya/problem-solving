// BOJ 6594 - 방정식 풀이
// 난이도: Gold II
// 푼 날짜: 2023-02-21
// https://www.acmicpc.net/problem/6594

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

class Term {
public:
    int x;
    int c;
    
    Term(int x, int c) {
        this->x = x;
        this->c = c;
    }
    
    Term add(Term t2) {
        return Term(this->x + t2.x, this->c + t2.c);
    }
    
    Term sub(Term t2) {
        return Term(this->x - t2.x, this->c - t2.c);
    }
    
    Term mul(Term t2) {
        return Term(this->x * t2.c + t2.x * this->c, this->c * t2.c);
    }
};

bool is_integer(string literal) {
    for (char c : literal) {
        if (c < '0' || c > '9') return false;
    }
    
    return true;
}

Term interpret_term(string str_term) {
    if (str_term == "x") return Term(1, 0);

    if (is_integer(str_term)) return Term(0, stoi(str_term));
    
    int paren_stack = 0;
    vector<char> operators;
    vector<int> op_indices;
    
    op_indices.push_back(-1);
    
    for (int i = 0; i < str_term.size(); i++) {
        char digit = str_term[i];
        switch (digit) {
            case '+':
            case '-':
            case '*':
                if (paren_stack == 0) {
                    op_indices.push_back(i);
                    operators.push_back(digit);
                }
                break;
            case '(':
                paren_stack++;
                break;
            case ')':
                paren_stack--;
                break;
            default:
                break;
        }
    }
    
    op_indices.push_back(str_term.size());
    
    if (operators.empty()) 
        return interpret_term(str_term.substr(1, str_term.size() - 2));
    
    vector<Term> terms;
    Term mid_term(0, 0);
    bool multiplying = false;
    
    for (int i = 0; i < operators.size(); i++) {
        switch (operators[i]) {
            case '+':
            case '-':
                if (multiplying) {
                    terms.push_back(mid_term);
                    multiplying = false;
                }
                else {
                    string lhs_str = str_term.substr(op_indices[i] + 1, op_indices[i + 1] - op_indices[i] - 1);
                    terms.push_back(interpret_term(lhs_str));
                }
                break;
            case '*':
                if (multiplying) {
                    string rhs_str = str_term.substr(op_indices[i + 1] + 1, op_indices[i + 2] - op_indices[i + 1] - 1);
                    mid_term = mid_term.mul(interpret_term(rhs_str));
                }
                else {
                    string lhs_str = str_term.substr(op_indices[i] + 1, op_indices[i + 1] - op_indices[i] - 1);
                    string rhs_str = str_term.substr(op_indices[i + 1] + 1, op_indices[i + 2] - op_indices[i + 1] - 1);
                    mid_term = (interpret_term(lhs_str)).mul(interpret_term(rhs_str));
                    multiplying = true;
                }
                
                if (i == operators.size() - 1) {
                    terms.push_back(mid_term);
                }
                
                break;
            default:
                break;
        }
    }
    
    if (!multiplying) {
        int index = op_indices.size() - 2;
        string last_str = str_term.substr(op_indices[index] + 1, str_term.size() - op_indices[index] - 1);
        terms.push_back(interpret_term(last_str));
    }
    
    Term final_term = terms[0];
    int i = 0;
    int index = 0;
    
    while (i < terms.size() - 1) {
        while (operators[index] == '*') 
            index++;

        if (operators[index] == '+') final_term = final_term.add(terms[i + 1]);
        else final_term = final_term.sub(terms[i + 1]);
        
        i++;
        index++;
    }
    
    return final_term;
}

void solve_equation(Term lhs, Term rhs) {
    if (lhs.x == rhs.x) {
        if (lhs.c == rhs.c) {
            cout << "Infinitely many solutions.\n";
        }
        else {
            cout << "No solution.\n";
        }
    }
    else {
        double numerator = ((double) rhs.c - (double) lhs.c);
        double denominator = ((double) lhs.x - (double) rhs.x);
        cout << "x = " << fixed << setprecision(6) << numerator / denominator << endl;
    }
    
    cout << endl;
}

int main() {
    string equation;
    int count = 1;
    
    while (cin >> equation) {
        cout << "Equation #" << count++ << endl;
        
        int equal_index = 0;
        for (int i = 0; i < equation.size(); i++) {
            if (equation[i] == '=') {
                equal_index = i;
                break;
            }
        }
        
        string lhs_str = equation.substr(0, equal_index);
        string rhs_str = equation.substr(equal_index + 1, equation.size());

        Term lhs = interpret_term(lhs_str);
        Term rhs = interpret_term(rhs_str);

        solve_equation(lhs, rhs);
    }

    return 0;
}
