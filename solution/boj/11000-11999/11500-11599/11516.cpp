// BOJ 11516 - Interpreter
// 난이도: Diamond V
// 푼 날짜: 2023-10-02
// https://www.acmicpc.net/problem/11516

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

int debug = 1;
unordered_set<string> op_tokens = {"+", "-", "*", "/", "%", "==", "<", "<=", ">", ">=", "!", "!=", "&&", "||"};

enum ExprKind {
    Int,
    Var,
    Group,
    Minus,
    Neg,
    Mul,
    Div,
    Mod,
    Add,
    Sub,
    Less,
    LessEqual,
    Greater,
    GreaterEqual,
    Equal,
    NotEqual,
    And,
    Or,
    Temp
};

enum StmtKind {
    List,
    If,
    While,
    Assign,
    Print
};

class Expr {
public:
    ExprKind kind = Int;
    int value = 0;
    char name = '_';
    string temp_str;
    
    Expr *lhs = NULL;
    Expr *rhs = NULL;
    Expr *inner = NULL;
    
    Expr() {}
    
    void EInt(int v) {
        this->kind = Int;
        this->value = v;
    }
    
    void EVar(char c) {
        this->kind = Var;
        this->name = c;
    }
    
    void EGroup(Expr *ex) {
        this->kind = Group;
        this->inner = ex;
    }
    
    void EMinus(Expr *ex) {
        this->kind = Minus;
        this->inner = ex;
    }
    
    void ENeg(Expr *ex) {
        this->kind = Neg;
        this->inner = ex;
    }
    
    void EMul(Expr *lhs, Expr *rhs) {
        this->kind = Mul;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EDiv(Expr *lhs, Expr *rhs) {
        this->kind = Div;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EMod(Expr *lhs, Expr *rhs) {
        this->kind = Mod;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EAdd(Expr *lhs, Expr *rhs) {
        this->kind = Add;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void ESub(Expr *lhs, Expr *rhs) {
        this->kind = Sub;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void ELess(Expr *lhs, Expr *rhs) {
        this->kind = Less;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void ELessEqual(Expr *lhs, Expr *rhs) {
        this->kind = LessEqual;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EGreater(Expr *lhs, Expr *rhs) {
        this->kind = Greater;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EGreaterEqual(Expr *lhs, Expr *rhs) {
        this->kind = GreaterEqual;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EEqual(Expr *lhs, Expr *rhs) {
        this->kind = Equal;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void ENotEqual(Expr *lhs, Expr *rhs) {
        this->kind = NotEqual;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EAnd(Expr *lhs, Expr *rhs) {
        this->kind = And;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void EOr(Expr *lhs, Expr *rhs) {
        this->kind = Or;
        this->lhs = lhs;
        this->rhs = rhs;
    }
    
    void ETemp(string ts) {
        this->kind = Temp;
        this->temp_str = ts;
    }
};

class Stmt {
public:
    StmtKind kind;
    Expr *expr = NULL;
    char name = '_';
    vector<Stmt *> inner;

    Stmt() {}
    
    void ListStmt(vector<Stmt *> stmts) {
        this->kind = List;
        inner = stmts;
    }
    
    void IfStmt(Expr *cond, Stmt *true_branch, Stmt *false_branch) {
        this->kind = If;
        this->expr = cond;
        this->inner.push_back(true_branch);
        this->inner.push_back(false_branch);
    }
    
    void WhileStmt(Expr *cond, Stmt *inner_stmt) {
        this->kind = While;
        this->expr = cond;
        this->inner.push_back(inner_stmt);
    }
    
    void AssignStmt(char name, Expr *expr) {
        this->kind = Assign;
        this->name = name;
        this->expr = expr;
    }
    
    void PrintStmt(Expr *expr) {
        this->kind = Print;
        this->expr = expr;
    }
};

void print_expr(Expr *expr);
void print_statement(Stmt *stmt, int tabs);
void resolve_expr(Expr *expr);
vector<Stmt *> parse_code(vector<string> &code, int &ln);
void interpret_statement(Stmt *stmt, vector<int> &variables);
int interpret_expr(Expr *expr, vector<int> &variables);
void dealloc_expr(Expr *expr);
void dealloc_statement(Stmt *stmt);

void resolve_expr(Expr *expr) {
    if (expr == NULL) return;
    if (expr->kind != Temp) return;

    string &code = expr->temp_str;
    // Pass 1: Slice code into tokens
    vector<string> tokens;
    int index = 0;
    while (code[index] == ' ' || code[index] == '\t') index++;
    
    // 0 if normal, 1 if parsing integer token, 2 if parsing group
    int mode = 0;
    int paren_start = -1;
    int depth = 0;
    while (index < code.size()) {
        if (mode == 2) {
            tokens[tokens.size() - 1] += code[index];
            
            if (code[index] == '(') 
                depth++;
            if (code[index] == ')') {
                if (--depth == 0)
                    mode = 0;
            }
            index++;
            continue;
        }
        
        if (code[index] < '0' || code[index] > '9') mode = 0;
        
        switch (code[index]) {
            case '(': {
                mode = 2;
                depth++;
                tokens.push_back("(");
                break;
            }
            case '+': {
                tokens.push_back("+");
                break;
            }
            case '-': {
                tokens.push_back("-");
                break;
            }
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9': {
                if (mode == 1) {
                    tokens.back() += code[index];
                }
                else {
                    mode = 1;
                    string a = "";
                    a += code[index];
                    tokens.push_back(a);
                }
                break;
            }
            case '|': {
                tokens.push_back("||");
                index++;
                break;
            }
            case '&': {
                tokens.push_back("&&");
                index++;
                break;
            }
            case '!': {
                if (code[index + 1] == '=') {
                    index++;
                    tokens.push_back("!=");
                }
                else {
                    tokens.push_back("!");
                }
                break;
            }
            case '*': {
                tokens.push_back("*");
                break;
            }
            case '/': {
                tokens.push_back("/");
                break;
            }
            case '%': {
                tokens.push_back("%");
                break;
            }
            case '<': {
                if (code[index + 1] == '=') {
                    tokens.push_back("<=");
                    index++;
                }
                else tokens.push_back("<");
                
                break;
            }
            case '>': {
                if (code[index + 1] == '=') {
                    tokens.push_back(">=");
                    index++;
                }
                else tokens.push_back(">");
                
                break;
            }
            case '=': {
                tokens.push_back("==");
                index++;
                break;
            }
            default: {
                if (code[index] != ' ') {
                    string a;
                    tokens.push_back(a + code[index]);
                }
                break;
            }
        }
        
        index++;
    }
    
    // Pass 2: Resolve temporary expressions into real expressions
    // Process temporary expressions in correct precedence.
    
    vector<Expr *> temp_exprs;
    for (string t: tokens) {
        Expr *new_expr = new Expr;
        if (t[0] == '(') {
            // cout << "\tResolve grouped expressions.\n";
            string inner = t.substr(1, t.size() - 2);
            Expr *inner_expr = new Expr;
            inner_expr->ETemp(inner);
            
            resolve_expr(inner_expr);
            new_expr->EGroup(inner_expr);
        }
        else if (t[0] >= '0' && t[0] <= '9') new_expr->EInt(stoi(t));
        else if (t[0] >= 'a' && t[0] <= 'z') new_expr->EVar(t[0]);
        else new_expr->ETemp(t);
        
        temp_exprs.push_back(new_expr);
    }
    
    // Handle expressions in precedence 6: -(unary), !
    stack<Expr *> st6;
    for (int i = (int) temp_exprs.size() - 1; i >= 0; i--) {
        Expr *ep = temp_exprs[i];
        bool found = false;
        
        if (ep->kind == Temp) {
            if (ep->temp_str == "!") {
                Expr *prev = st6.top();
                st6.pop();
                
                Expr *unary_expr = new Expr;
                unary_expr->ENeg(prev);
                
                st6.push(unary_expr);
                
                found = true;
            }
            else if (ep->temp_str == "-") {
                // When would minus operator be unary?
                // 1. It is at the beginning of everything
                if (i == 0) {
                    Expr *prev = st6.top();
                    st6.pop();
                    
                    Expr *unary_expr = new Expr;
                    unary_expr->EMinus(prev);
                    st6.push(unary_expr);
                    
                    found = true;
                }
                else {
                    // 2. It is right after the operator
                    Expr *bef = temp_exprs[i - 1];
                    
                    if (bef->kind == Temp && op_tokens.find(bef->temp_str) != op_tokens.end()) {
                        Expr *prev = st6.top();
                        st6.pop();
                        
                        Expr *unary_expr = new Expr;
                        unary_expr->EMinus(prev);
                        st6.push(unary_expr);
                        
                        found = true;
                    }
                }
            }
        }
        
        if (!found) st6.push(ep);
    }
    
    // Handle expressions in precedence 5: * / %
    deque<Expr *> dq5;
    while (!st6.empty()) {
        Expr *e = st6.top();
        st6.pop();
        
        bool succ = false;
        if (e->kind == Temp && (e->temp_str == "*" || e->temp_str == "/" || e->temp_str == "%")) {
            Expr *lhs = dq5.back();
            dq5.pop_back();
            
            Expr *rhs = st6.top();
            st6.pop();
            
            Expr *new_expr = new Expr;
            if (e->temp_str == "*") {
                new_expr->EMul(lhs, rhs);
            }
            else if (e->temp_str == "/") {
                new_expr->EDiv(lhs, rhs);
            }
            else {
                new_expr->EMod(lhs, rhs);
            }
            dq5.push_back(new_expr);
        }
        else dq5.push_back(e);
    }
    
    // Handle expressions in precedence 4: + -
    deque<Expr *> dq4;
    while (!dq5.empty()) {
        Expr *e = dq5.front();
        dq5.pop_front();;
        
        if (e->kind == Temp && (e->temp_str == "+" || e->temp_str == "-")) {
            Expr *lhs = dq4.back();
            dq4.pop_back();
            
            Expr *rhs = dq5.front();
            dq5.pop_front();
            
            Expr *new_expr = new Expr;
            if (e->temp_str == "+") {
                new_expr->EAdd(lhs, rhs);
            }
            else {
                new_expr->ESub(lhs, rhs);
            }
            dq4.push_back(new_expr);
        }
        else dq4.push_back(e);
    }
    
    // Handle expressions in precedence 3: < <= > >=
    deque<Expr *> dq3;
    while (!dq4.empty()) {
        Expr *e = dq4.front();
        dq4.pop_front();
        
        if (e->kind == Temp && (e->temp_str == "<" || e->temp_str == "<=" || e->temp_str == ">" || e->temp_str == ">=")) {
            Expr *lhs = dq3.back();
            dq3.pop_back();
            
            Expr *rhs = dq4.front();
            dq4.pop_front();
            
            Expr *new_expr = new Expr;
            if (e->temp_str == "<") {
                new_expr->ELess(lhs, rhs);
            }
            else if (e->temp_str == "<=") {
                new_expr->ELessEqual(lhs, rhs);
            }
            else if (e->temp_str == ">") {
                new_expr->EGreater(lhs, rhs);
            }
            else {
                new_expr->EGreaterEqual(lhs, rhs);
            }
            dq3.push_back(new_expr);
        }
        else dq3.push_back(e);
    }
    
    // Handle expressions in precedence 2: == !=
    deque<Expr *> dq2;
    while (!dq3.empty()) {
        Expr *e = dq3.front();
        dq3.pop_front();

        if (e->kind == Temp && (e->temp_str == "==" || e->temp_str == "!=")) {
            Expr *lhs = dq2.back();
            dq2.pop_back();
            
            Expr *rhs = dq3.front();
            dq3.pop_front();
            
            Expr *new_expr = new Expr;
            if (e->temp_str == "==") {
                new_expr->EEqual(lhs, rhs);
            }
            else {
                new_expr->ENotEqual(lhs, rhs);
            }
            
            dq2.push_back(new_expr);
        }
        else dq2.push_back(e);
    }
    
    // Handle expressions in precedence 1: &&
    deque<Expr *> dq1;
    while (!dq2.empty()) {
        Expr *e = dq2.front();
        dq2.pop_front();
        
        if (e->kind == Temp && e->temp_str == "&&") {
            Expr *lhs = dq1.back();
            dq1.pop_back();
            
            Expr *rhs = dq2.front();
            dq2.pop_front();
            
            Expr *new_expr = new Expr;
            new_expr->EAnd(lhs, rhs);

            dq1.push_back(new_expr);
        }
        else dq1.push_back(e);
    }
    
    // Handle expressions in precedence 0: ||
    deque<Expr *> dq0;
    while (!dq1.empty()) {
        Expr *e = dq1.front();
        dq1.pop_front();
        
        if (e->kind == Temp && e->temp_str == "||") {
            Expr *lhs = dq0.back();
            dq0.pop_back();
            
            Expr *rhs = dq1.front();
            dq1.pop_front();
            
            Expr *new_expr = new Expr;
            new_expr->EOr(lhs, rhs);
            
            dq0.push_back(new_expr);
        }
        else dq0.push_back(e);
    }
    
    // End.
    Expr *final_expr = dq0.front();
    *expr = *final_expr;
    delete final_expr;
    return;
}

vector<Stmt *> parse_code(vector<string> &code, int &ln) {
    vector<Stmt *> stmt_total;
    Stmt *if_temp = NULL;
    
    while (ln < code.size()) {
        Stmt *new_stmt = new Stmt;
        
        int blanks = 0;
        while (code[ln][blanks] == ' ' || code[ln][blanks] == '\t') blanks++;
        
        if (code[ln].find("end") != string::npos) {
            if (if_temp) {
                new_stmt->ListStmt(stmt_total);
                vector<Stmt *> if_struct = {if_temp, new_stmt};
                stmt_total = if_struct;
            }
            else {
                new_stmt->ListStmt(stmt_total);
                stmt_total = vector<Stmt *>();
                stmt_total.push_back(new_stmt);
            }
            
            break;
        }
        else if (code[ln].find("if") != string::npos) {
            Expr *cond_expr = new Expr;
            cond_expr->ETemp(code[ln].substr(blanks + 2));
            resolve_expr(cond_expr);
            
            ln++;
            vector<Stmt *> st_if = parse_code(code, ln);
            Stmt *b1 = st_if[0];
            Stmt *b2 = (st_if.size() > 1) ? st_if[1] : NULL;
            
            new_stmt->IfStmt(cond_expr, b1, b2);
            stmt_total.push_back(new_stmt);
        }
        else if (code[ln].find("while") != string::npos && code[ln].find("end") == string::npos) {
            Expr *cond_expr = new Expr;
            cond_expr->ETemp(code[ln].substr(blanks + 5));
            resolve_expr(cond_expr);
            
            ln++;
            vector<Stmt *> st_while = parse_code(code, ln);
            Stmt *inn = new Stmt;
            inn->ListStmt(st_while);
            
            new_stmt->WhileStmt(cond_expr, inn);
            stmt_total.push_back(new_stmt);
        }
        else if (code[ln].find("set") != string::npos) {
            int index = blanks + 3;
            while (code[ln][index] == ' ' || code[ln][index] == '\t') index++;
            
            char name = code[ln][index];
            index++;
            while (code[ln][index] == ' ' || code[ln][index] == '\t') index++;
            index++;
            
            Expr *assign_expr = new Expr;
            assign_expr->ETemp(code[ln].substr(index));
            resolve_expr(assign_expr);
            new_stmt->AssignStmt(name, assign_expr);
            
            stmt_total.push_back(new_stmt);
        }
        else if (code[ln].find("print") != string::npos) {
            Expr *print_expr = new Expr;
            print_expr->ETemp(code[ln].substr(blanks + 5));
            resolve_expr(print_expr);
            
            new_stmt->PrintStmt(print_expr);
            
            stmt_total.push_back(new_stmt);
        }
        else if (code[ln].find("else") != string::npos) {
            // cout << "Found else token\n";
            if_temp = new_stmt;
            if_temp->ListStmt(stmt_total);
            stmt_total = vector<Stmt *>();
        }
        
        ln++;
    }
    
    return stmt_total;
}

void interpret_statement(Stmt *stmt, vector<int> &variables) {
    if (!stmt) return;
    
    switch (stmt->kind) {
        case List: {
            for (Stmt* &s: stmt->inner) {
                interpret_statement(s, variables);
            }
            
            break;
        }
        case If: {
            Expr *cond_expr = stmt->expr;
            
            if (interpret_expr(cond_expr, variables)) {
                interpret_statement(stmt->inner[0], variables);
            }
            else {
                interpret_statement(stmt->inner[1], variables);
            }
            
            break;
        }
        case While: {
            Expr *cond_expr = stmt->expr;
            vector<Stmt *> &inner_stmt = stmt->inner;
            
            while (interpret_expr(cond_expr, variables)) {
                for (Stmt* &s: inner_stmt) {
                    interpret_statement(s, variables);
                }
            }
            
            break;
        }
        case Assign: {
            char name = stmt->name;
            Expr *assign_expr = stmt->expr;
            
            int assign_interp = interpret_expr(assign_expr, variables);
            variables[name - 'a'] = assign_interp;
            break;
        }
        case Print: {
            Expr *print_expr = stmt->expr;
            
            cout << interpret_expr(print_expr, variables) << "\n";
            break;
        }
    }
}

int interpret_expr(Expr *expr, vector<int> &variables) {
    if (!expr) return 0;
    
    switch (expr->kind) {
        case Int: {
            return expr->value;
        }
        case Var: {
            return variables[expr->name - 'a'];
        }
        case Group: {
            return interpret_expr(expr->inner, variables);
        }
        case Minus: {
            return -interpret_expr(expr->inner, variables);
        }
        case Neg: {
            int interp = interpret_expr(expr->inner, variables);
            if (interp) return 0;
            else return 1;
        }
        case Mul: {
            return interpret_expr(expr->lhs, variables) * interpret_expr(expr->rhs, variables);
        }
        case Div: {
            return interpret_expr(expr->lhs, variables) / interpret_expr(expr->rhs, variables);
        }
        case Mod: {
            return interpret_expr(expr->lhs, variables) % interpret_expr(expr->rhs, variables);
        }
        case Add: {
            return interpret_expr(expr->lhs, variables) + interpret_expr(expr->rhs, variables);
        }
        case Sub: {
            return interpret_expr(expr->lhs, variables) - interpret_expr(expr->rhs, variables);
        }
        case Less: {
            bool cond = interpret_expr(expr->lhs, variables) < interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case LessEqual: {
            bool cond = interpret_expr(expr->lhs, variables) <= interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case Greater: {
            bool cond = interpret_expr(expr->lhs, variables) > interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case GreaterEqual: {
            bool cond = interpret_expr(expr->lhs, variables) >= interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case Equal: {
            bool cond = interpret_expr(expr->lhs, variables) == interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case NotEqual: {
            bool cond = interpret_expr(expr->lhs, variables) != interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case And: {
            bool cond = interpret_expr(expr->lhs, variables) && interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        case Or: {
            bool cond = interpret_expr(expr->lhs, variables) || interpret_expr(expr->rhs, variables);
            return (cond ? 1 : 0);
        }
        default: {
            cout << "Unresolved expression exists!!!\n";
            exit(expr->kind);
        }
    }
    return 0;
}

void dealloc_expr(Expr *expr) {
    if (!expr) return;
    
    if (expr->lhs) {
        dealloc_expr(expr->lhs);
    }
    
    if (expr->rhs) {
        dealloc_expr(expr->rhs);
    }
    
    if (expr->inner) {
        dealloc_expr(expr->inner);
    }
    
    delete expr;
}

void dealloc_statement(Stmt *stmt) {
    if (!stmt) return;
    
    if (stmt->expr) dealloc_expr(stmt->expr);
    
    for (Stmt *s: stmt->inner) {
        if (s) dealloc_statement(s);
    }
    
    delete stmt;
}

void print_expr(Expr *expr) {
    if (!debug) return;
    if (!expr) return;
    
    switch (expr->kind) {
        case Int: {
            cout << "Int(" << expr->value << ")";
            break;
        }
        case Var: {
            cout << "Var(" << expr->name << ")";
            break;
        }
        case Group: {
            cout << "Group(";
            print_expr(expr->inner);
            cout << ")";
            break;
        }
        case Minus: {
            cout << "Minus(";
            print_expr(expr->inner);
            cout << ")";
            break;
        }
        case Neg: {
            cout << "Neg(";
            print_expr(expr->inner);
            cout << ")";
            break;
        }
        case Mul: {
            cout << "Mul(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Div: {
            cout << "Div(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Mod: {
            cout << "Mod(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Add: {
            cout << "Add(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Sub: {
            cout << "Sub(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Less: {
            cout << "Less(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case LessEqual: {
            cout << "LessEqual(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Greater: {
            cout << "Greater(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case GreaterEqual: {
            cout << "GreaterEqual(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Equal: {
            cout << "Equal(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case NotEqual: {
            cout << "NotEqual(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case And: {
            cout << "And(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Or: {
            cout << "Or(";
            print_expr(expr->lhs);
            cout << ", ";
            print_expr(expr->rhs);
            cout << ")";
            break;
        }
        case Temp: {
            cout << "Temp(" << expr->temp_str << ")";
            break;
        }
        default: {
            cout << "Unknown expression type: " << expr->kind << "\n";
            break;
        }
    }
}

void print_statement(Stmt *stmt, int tabs) {
    if (!debug) return;
    if (!stmt) return;
    string ts(tabs, '\t');
    
    switch (stmt->kind) {
        case List: {
            cout << ts << "{\n";
            for (Stmt *s: stmt->inner) {
                print_statement(s, tabs + 1);
            }
            cout << ts << "}\n";
            break;
        }
        case If: {
            cout << ts << "If(\n";
            cout << string(tabs + 1, '\t');
            print_expr(stmt->expr);
            cout << "\n";
            for (Stmt *s: stmt->inner) {
                print_statement(s, tabs + 1);
            }
            cout << ts << ")\n";
            break;
        }
        case While: {
            cout << ts << "While(\n";
            cout << string(tabs + 1, '\t');
            print_expr(stmt->expr);
            cout << ",\n";
            for (Stmt *s: stmt->inner) {
                print_statement(s, tabs + 1);
            }
            cout << ts << ")\n";
            break;
        }
        case Assign: {
            cout << ts << "Assign(" << stmt->name << ", ";
            print_expr(stmt->expr);
            cout << ")\n";
            break;
        }
        case Print: {
            cout << ts << "Print(";
            print_expr(stmt->expr);
            cout << ")\n";
            break;
        }
    }
}

int main() {
    fastio;
    
    while (1) {
        int n;
        cin >> n;
        
        if (n == 0) break;
        cin.get();
        
        vector<string> code(n);
        vector<int> variables(26);
        
        for (int i = 0; i < n; i++) {
            std::getline(cin, code[i]);
        }
        
        int ln = 0;
        vector<Stmt *> parsed_stmts = parse_code(code, ln);
        Stmt *total_stmt = new Stmt;
        total_stmt->ListStmt(parsed_stmts);

        interpret_statement(total_stmt, variables);
    }
}
