// BOJ 3586 - 방정식
// 난이도: Platinum IV
// 푼 날짜: 2026-12-09
// https://www.acmicpc.net/problem/3586

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

ll gcd(ll a, ll b) {
    ll c = max(a, b);
    ll d = min(a, b);

    if (d == 0) return c;

    return gcd(d, c % d);
}

class Number {
public:
    ll a;
    ll b;

    Number(): a(0), b(0) {}
    Number(ll a, ll b) {
        ll v = gcd(abs(a), abs(b));

        this->a = a / v;
        this->b = b / v;

        if (this->b < 0) {
            this->b = -this->b;
            this->a = -this->a;
        }
    }

    Number operator+(const Number &other) {
        if (this->is_nan() || other.is_nan()) return Number();

        return Number(this->a * other.b + this->b * other.a, this->b * other.b);
    }

    Number operator-(const Number &other) {
        if (this->is_nan() || other.is_nan()) return Number();

        return Number(this->a * other.b - this->b * other.a, this->b * other.b);
    }

    Number operator*(const Number &other) {
        if (this->is_nan() || other.is_nan()) return Number();

        return Number(this->a * other.a, this->b * other.b);
    }

    Number operator/(const Number &other) {
        if (this->is_nan() || other.is_nan() || other.a == 0) return Number();

        return Number(this->a * other.b, this->b * other.a);
    }

    bool is_nan() const {
        return a == 0 && b == 0;
    }

    bool is_zero() const {
        return a == 0 && b == 1;
    }
};

class Expr {
public:
    bool variable_related = false;

    virtual Number evaluate(const Number &x) = 0;
    // 디버그용: 식을 BinOp(+, Integer(4), Variable) 꼴의 문자열로
    virtual string debug() const = 0;
    virtual ~Expr() = default;
};

// cerr << *e 또는 cerr << e (shared_ptr) 로 출력
ostream &operator<<(ostream &os, const Expr &e) {
    return os << e.debug();
}
ostream &operator<<(ostream &os, const shared_ptr<Expr> &e) {
    return e ? os << *e : os << "null";
}

class Variable : public Expr {
public:
    Variable() {
        this->variable_related = true;
    }

    Number evaluate(const Number &x) override {
        return Number(x);
    }

    string debug() const override {
        return "Variable";
    }
};

class Constant : public Expr {
public:
    Number value;

    Constant(Number value) : value(value) {}

    Number evaluate(const Number &x) override {
        return value;
    }

    string debug() const override {
        if (value.b == 1) return format("Integer({})", value.a);
        return format("Integer({}/{})", value.a, value.b);
    }
};

class BinaryOp : public Expr {
public:
    char c;
    shared_ptr<Expr> lhs;
    shared_ptr<Expr> rhs;

    BinaryOp(char c, shared_ptr<Expr> e1, shared_ptr<Expr> e2) : c(c), lhs(e1), rhs(e2) {
        this->variable_related = lhs->variable_related || rhs->variable_related;
    }

    Number evaluate(const Number &x) override {
        Number v1 = lhs->evaluate(x);
        Number v2 = rhs->evaluate(x);

        if (c == '+') {
            return v1 + v2;
        }
        else if (c == '-') {
            return v1 - v2;
        }
        else if (c == '*') {
            return v1 * v2;
        }
        else if (c == '/') {
            return v1 / v2;
        }

        return Number();
    }

    string debug() const override {
        return format("BinOp({}, {}, {})", c, lhs->debug(), rhs->debug());
    }
};

Number dummy;
bool degenerate = false;

// LHS: x-related. RHS: not x-related
pair<shared_ptr<Expr>, shared_ptr<Expr>> solve(shared_ptr<Expr> global_lhs, shared_ptr<Expr> global_rhs) {
    // 0 = 0 case
    if (!global_lhs->variable_related && !global_rhs->variable_related) {
        return make_pair(global_lhs, global_rhs);
    }
    // cerr << "solve: " << global_lhs << " = " << global_rhs << "\n";

    if (auto bo = dynamic_pointer_cast<BinaryOp>(global_lhs)) {
        shared_ptr<Expr> e1 = bo->lhs;
        shared_ptr<Expr> e2 = bo->rhs;

        if (bo->c == '+') {
            if (e1->variable_related) {
                return solve(e1, make_shared<BinaryOp>('-', global_rhs, e2));
            }
            else {
                return solve(e2, make_shared<BinaryOp>('-', global_rhs, e1));
            }
        }
        else if (bo->c == '-') {
            if (e1->variable_related) {
                return solve(e1, make_shared<BinaryOp>('+', global_rhs, e2));
            }
            else {
                // e1 - e2 = RHS -> e2 = e1 - RHS
                return solve(e2, make_shared<BinaryOp>('-', e1, global_rhs));
            }
        }
        else if (bo->c == '*') {
            // Handle 0 * X = ? case here. Return as it is.
            if (e1->variable_related) {
                Number v2 = e2->evaluate(dummy);
                if (v2.is_zero()) {
                    degenerate = true;
                    return make_pair(e2, global_rhs);
                }
                return solve(e1, make_shared<BinaryOp>('/', global_rhs, e2));
            }
            else {
                Number v1 = e1->evaluate(dummy);
                if (v1.is_zero()) {
                    degenerate = true;
                    return make_pair(e1, global_rhs);
                }

                return solve(e2, make_shared<BinaryOp>('/', global_rhs, e1));
            }
        }
        else {
            if (e1->variable_related) {
                // e1 / e2 = RHS -> e1 = RHS * e2
                return solve(e1, make_shared<BinaryOp>('*', global_rhs, e2));
            }
            else {
                // e1 / e2 = RHS -> e2 = e1 / RHS
                // If RHS is evaluated to zero, it is degenerate.
                // Put that case into e2 * RHS = e1.
                if (global_rhs->evaluate(dummy).is_zero()) {
                    return solve(make_shared<BinaryOp>('*', e2, global_rhs), e1);
                }

                return solve(e2, make_shared<BinaryOp>('/', e1, global_rhs));
            }
        }
    }
    else {
        return make_pair(global_lhs, global_rhs);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    stack<shared_ptr<Expr>> st;
    string s;

    while (cin >> s) {
        if (s[0] >= '0' && s[0] <= '9') {
            st.push(make_unique<Constant>(Number(stoll(s), 1)));
        }
        else if (s[0] == 'X') {
            st.push(make_unique<Variable>());
        }
        else {
            shared_ptr<Expr> e2 = std::move(st.top());
            st.pop();
            shared_ptr<Expr> e1 = std::move(st.top());
            st.pop();

            st.push(make_shared<BinaryOp>(s[0], e1, e2));
        }
    }

    shared_ptr<Expr> final_expr = st.top();
    auto [lhs, rhs] = solve(final_expr, make_shared<Constant>(Number(0, 1)));

    Number ans = rhs->evaluate(dummy);

    if (!lhs->variable_related && !rhs->variable_related) {
        if (degenerate) {
            // Case where the final equation was 0 * X = K.
            if (ans.is_zero()) {
                cerr << "0 X = 0\n";
                cout << "MULTIPLE";
            }
            else {
                cerr << "0 X = K";
                cout << "NONE";
            }
        }
        else {
            // Case where there was no X in the equation.
            if (lhs->evaluate(dummy).is_zero()) {
                cout << "MULTIPLE";
            }
            else {
                cout << "NONE";
            }
        }
    }
    else {
        // X = ? case. Evaluate final_expr again.
        if (final_expr->evaluate(ans).is_nan()) {
            // cout << "Invalid solution, so\n";
            cout << "NONE";
        }
        else {
            cout << format("X = {}/{}", ans.a, ans.b);
        }
    }

    return 0;
}
