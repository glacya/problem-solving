// BOJ 20307 - <em><strong><span style="color:#e74c3c;">R</span><span style="color:#f1c40f;">R</span><span style="color:#1abc9c;">E</span><span style="color:#3498db;">F</span></strong></em>
// 난이도: Platinum III
// 푼 날짜: 2023-03-27
// https://www.acmicpc.net/problem/20307

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

typedef __int128 bint;

bint gcd(bint a, bint b) {
    if (a == 0 || min(a, b) == 1) return 1;
    
    if (a == b) return a;
    else if (a < b) return gcd(a, b - a);
    else return gcd (b, a - b);
}

bint absol(bint a) {
    return a > 0 ? a : -a;
}

string to_string(const bint &b) {
    bint a = 0xffffffffffffffff;
    string output;
    
    if (b / a != 0 || ((~b) / a) != 0) {
        output += to_string((int64_t) (b >> 64));
    }
    output += to_string((int64_t) (b & a));
    
    return output;
}

class Fraction {
    public:
    bint n;
    bint d;
    
    Fraction() {
        this->n = 1;
        this->d = 1;
    }
    
    Fraction(bint n, bint d) {
        this->n = n;
        this->d = d;
        this->reduce();
    }
    
    void reduce() {
        if (this->n == 0) {
            this->d = 1;
        }
        else {
            bint divisor = gcd(absol(this->n), this->d);
            this->n /= divisor;
            this->d /= divisor; 
        }
    }
    
    Fraction reciprocal() {
        if (this->n == 0) return Fraction();
        else if (this->n < 0) {
            return Fraction(-this->d, -this->n);
        }
        else return Fraction(this->d, this->n);
    }
    
    Fraction negate() {
        return Fraction(-this->n, this->d);
    }
    
    bool operator==(const Fraction &rhs) {
        if (this->n == 0 && rhs.n == 0) return true;
        
        return (this->n == rhs.n) && (this->d == rhs.d);
    }
    
    bool operator!=(const Fraction &rhs) {
        return !operator==(rhs);
    }
};

std::ostream &operator<<(std::ostream &os, Fraction const &m) {
    string output;
    if (m.d == 1) {
        output = to_string(m.n);
    }
    else if (m.n == 0) {
        output = "0";
    }
    else {
        output = to_string(m.n) + "/" + to_string(m.d);
    }
    
    return os << output;
}

Fraction add(Fraction f1, Fraction f2) {
    if (f1.d == f2.d) {
        return Fraction(f1.n + f2.n, f1.d);
    }
    else {
        return Fraction(f1.n * f2.d + f1.d * f2.n, f1.d * f2.d);
    }
}

Fraction multiply(Fraction f1, Fraction f2) {
    return Fraction(f1.n * f2.n, f1.d * f2.d);
}

Fraction parse(string entry) {
    auto pos = entry.find_first_of('/');
    if (pos != std::string::npos) {
        return Fraction(stoi(entry.substr(0, pos)), 
                stoi(entry.substr(pos + 1, std::string::npos)));
    }
    else return Fraction(stoi(entry), 1);
}

vector<Fraction> multiply_row(vector<Fraction> row, Fraction f) {
    vector<Fraction> new_row;
    for (Fraction entry: row) {
        new_row.push_back(multiply(entry, f));
    }
    return new_row;
}

vector<Fraction> add_row(vector<Fraction> row1, vector<Fraction> row2) {
    vector<Fraction> new_row;
    for (int i = 0; i < row1.size(); i++) {
        new_row.push_back(add(row1[i], row2[i]));
    }
    return new_row;
}



int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<Fraction>> matrix;
    for (int i = 0; i < N; i++) {
        vector<Fraction> row(M);
        
        for (int j = 0; j < M; j++) {
            string entry;
            cin >> entry;
            row[j] = parse(entry);
        }
        
        matrix.push_back(row);
    }
    
    Fraction zero(0, 1);
    for (int i = 0; i < N; i++) {
        bool swapped = false;
        if (matrix[i][i] == zero) {
            for (int j = i + 1; j < N; j++) {
                if (matrix[j][i] != zero) {
                    auto temp_row = matrix[i];
                    matrix[i] = matrix[j];
                    matrix[j] = temp_row;
                    swapped = true;
                    break;
                }
            }
            if (!swapped) continue;
        }

        matrix[i] = multiply_row(matrix[i], matrix[i][i].reciprocal());
        for (int j = i + 1; j < N; j++) {
            if (matrix[j][i] != zero) {
                auto new_row = multiply_row(matrix[i], matrix[j][i].negate());
                matrix[j] = add_row(matrix[j], new_row);
            }
        }
    }
    
    // cout << "Row echelon form\n";
    // for (auto v : matrix) {
    //     for (auto s : v) {
    //         cout << s << " ";
    //     }
    //     cout << endl;
    // }
    
    for (int i = N - 1; i >= 0; i--) {
        for (int j = 0; j < M; j++) {
            if (matrix[i][j] != zero) {
                // cout << "nonzero value at " << i << " " << j << endl;
                for (int k = i - 1; k >= 0; k--) {
                    if (matrix[k][j] != zero) {
                        // cout << "matrix[" << k << "][" << j << "] = " << matrix[k][j] << endl;
                        // cout << "negated value = " << matrix[k][j].negate() << endl;
                        // cout << "new row: ";
                        
                        auto new_row = multiply_row(matrix[i], matrix[k][j].negate());
                        // for (auto e: new_row) {
                        //     cout << e << " ";
                        // }
                        // cout << endl;
                        matrix[k] = add_row(matrix[k], new_row);
                        
                        // cout << "matrix now:\n";
                        
                        // for (auto v : matrix) {
                        //     for (auto s : v) {
                        //         cout << s << " ";
                        //     }
                        //     cout << endl;
                        // }
                        
                    }
                }
                break;
            }
        }
    }
    
    // cout << "RREF:\n";
    
    for (auto v : matrix) {
        for (auto s : v) {
            cout << s << " ";
        }
        cout << endl;
    }
    
    return 0;
}
