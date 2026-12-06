// BOJ 11374 - The Magic Word
// 난이도: Unrated
// 푼 날짜: 2026-12-06
// https://www.acmicpc.net/problem/11374

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

bool is_alphabetic(const string &s) {
    for (char c: s) {
        if (!(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z')) return false;
    }
    return true;
}

class Env {
public:
    unordered_map<string, ll> integers;
    unordered_map<string, vector<ll>> arrays;
    unordered_map<string, int> labels;
};

class Expr {
public:
    virtual ll evaluate(Env &env) = 0;
    virtual void assign(Env &env, ll v) {}
    virtual bool assignable() { return false; }
    virtual ~Expr() = default;
};

class ConstantInt : public Expr {
public:
    ll value;

    ConstantInt(ll v): value(v) {}

    ll evaluate(Env &env) override {
        return value;
    }
};

class Identifier : public Expr {
public:
    string id;

    Identifier(const string &x): id(x) {}

    ll evaluate(Env &env) override {
        return env.integers[id];
    }

    void assign(Env &env, ll v) override {
        env.integers[id] = v;
    }
};

class ArraySubscript: public Expr {
public:
    string array_name;
    unique_ptr<Expr> index;

    ArraySubscript(string name, unique_ptr<Expr> index):
        array_name(name), index(std::move(index)) {}

    ll evaluate(Env &env) override {
        vector<ll> &vec = env.arrays[array_name];
        return vec[index->evaluate(env)];
    }

    void assign(Env &env, ll v) override {
        vector<ll> &vec = env.arrays[array_name];
        vec[index->evaluate(env)] = v;
    }
};

unique_ptr<Expr> parse(const string &expr) {
    size_t pos = expr.find_first_of('[');

    if (expr.find('[') != string::npos) {
        return make_unique<ArraySubscript>(ArraySubscript(
            expr.substr(0, pos),
            parse(expr.substr(pos + 1, expr.size() - pos - 2))
        ));
    }
    else if (is_alphabetic(expr)) {
        return make_unique<Identifier>(expr);
    }
    else {
        return make_unique<ConstantInt>(stoll(expr));
    }
}

class Instruction {
public:
    string opcode;
    unique_ptr<Expr> e1;
    unique_ptr<Expr> e2;
    string label;

    Instruction() {}
    Instruction(string &code): opcode(code) {}
    Instruction(string &code, unique_ptr<Expr> &e): opcode(code), e1(std::move(e)) {}
    Instruction(string &code, string &label): opcode(code), label(label) {}
    Instruction(string &code, unique_ptr<Expr> &e1, string &label): opcode(code), e1(std::move(e1)), label(label) {}
    Instruction(string &code, unique_ptr<Expr> &e1, unique_ptr<Expr> &e2): opcode(code), e1(std::move(e1)), e2(std::move(e2)) {}
    Instruction(string &code, unique_ptr<Expr> &e1, unique_ptr<Expr> &e2, string &label): 
        opcode(code), e1(std::move(e1)), e2(std::move(e2)), label(label) {}

    // Return -1 if you should move to next instruction.
    // Return -2 if you should end the loop.
    // Return nonnegative value if you should jump to that address.
    int execute(Env &env) {
        // cerr << "EXECUTE opcode " << opcode << "\n";

        if (opcode == "arth") {
            // goto op1
            return env.labels[label];
        }
        else if (opcode == "pen") {
            // if op1 < op2, goto op3
            ll i1 = e1->evaluate(env);
            ll i2 = e2->evaluate(env);

            if (i1 < i2) {
                return env.labels[label];
            }
            else {
                return -1;
            }
        }
        else if (opcode == "muindor") {
            // if op1 == op2, goto op3
            ll i1 = e1->evaluate(env);
            ll i2 = e2->evaluate(env);

            if (i1 == i2) {
                return env.labels[label];
            }
            else {
                return -1;
            }
        }
        else if (opcode == "sad") {
            // label op1. Do nothing, since we have already scanned label addresses
            return -1;
        }
        else if (opcode == "tangado") {
            // declare op1 as an int, set to 0
            env.integers[label] = 0;
            return -1;
        }
        else if (opcode == "ost") {
            // declare op1 as an int array of size op2
            ll i1 = e1->evaluate(env);
            env.arrays[label] = vector<ll>(i1, 0);
            return -1;
        }
        else if (opcode == "teithant") {
            // print op1 (string) followed by a newline
            cout << label << "\n";
            return -1;
        }
        else if (opcode == "canad") {
            // print op1 (var) followed by a newline
            cout << e1->evaluate(env) << "\n";
            return -1;
        }
        else if (opcode == "anno") {
            // op1 := op2
            e1->assign(env, e2->evaluate(env));
            return -1;
        }
        else if (opcode == "aderthad") {
            // op1 := op1 + op2
            e1->assign(env, e1->evaluate(env) + e2->evaluate(env));
            return -1;
        }
        else if (opcode == "adlanna") {
            // op1 := op1 / op2 (integer division)
            e1->assign(env, e1->evaluate(env) / e2->evaluate(env));
            return -1;
        }
        else if (opcode == "adlegi") {
            // op1 := op1 - op2
            e1->assign(env, e1->evaluate(env) - e2->evaluate(env));
            return -1;
        }
        else if (opcode == "athrado") {
            // op1 := op1 * op2
            e1->assign(env, e1->evaluate(env) * e2->evaluate(env));
            return -1;
        }
        else if (opcode == "awarthad") {
            // exit
            return -2;
        }

        // Should never reach here.
        return -2;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Instruction> instructions;
    Env env;
    
    int line_num = 0;
    while (true) {
        string line;
        getline(cin, line);

        stringstream ss(line);

        string opcode;
        ss >> opcode;

        Instruction instruction;

        if (opcode == "arth" 
            || opcode == "sad"
        ) {
            string lbl;
            ss >> lbl;
            instruction = Instruction(opcode, lbl);

            if (opcode == "sad") {
                env.labels[lbl] = line_num;
            }
        }
        else if (opcode == "tangado") {
            string name;
            ss >> name;
            instruction = Instruction(opcode, name);
        }
        else if (opcode == "canad") {
            string name;
            ss >> name;
            unique_ptr<Expr> e1 = parse(name);
            instruction = Instruction(opcode, e1);
        }
        else if (opcode == "pen"
            || opcode == "muindor"
        ) {
            string var1, var2, lbl;
            ss >> var1 >> var2 >> lbl;
            unique_ptr<Expr> e1 = parse(var1);
            unique_ptr<Expr> e2 = parse(var2);
            instruction = Instruction(opcode, e1, e2, lbl);
        }
        else if (opcode == "ost") {
            string name, var2;
            ss >> name >> var2;
            unique_ptr<Expr> e2 = parse(var2);
            instruction = Instruction(opcode, e2, name);
        }
        else if (opcode == "anno"
            || opcode == "aderthad"
            || opcode == "adlanna"
            || opcode == "adlegi"
            || opcode == "athrado"
        ) {
            string var1, var2;
            ss >> var1 >> var2;
            unique_ptr<Expr> e1 = parse(var1);
            unique_ptr<Expr> e2 = parse(var2);
            instruction = Instruction(opcode, e1, e2);
        }
        else if (opcode == "awarthad") {
            instruction = Instruction(opcode);
        }
        else if (opcode == "teithant") {
            string str;
            getline(ss >> ws, str);
            str = str.substr(1, str.size() - 2);

            instruction = Instruction(opcode, str);
        }
        else {
            break;
        }

        instructions.push_back(std::move(instruction));
        line_num++;

        // cout << line << "\n";
    }

    int address = 0;

    while (address < (int) instructions.size()) {
        // cerr << "Moving on to address " << address << "\n";
        Instruction &inst = instructions[address];

        int result = inst.execute(env);
        
        if (result == -2) {
            break;
        }
        else if (result == -1) {
            address++;
        }
        else {
            address = result;
        }
    }

    return 0;
}
