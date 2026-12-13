// BOJ 12020 - LU 분해
// 난이도: Unrated
// 푼 날짜: 2023-05-27
// https://www.acmicpc.net/problem/12020

#include <iostream>
#include <vector>

using namespace std;
typedef vector<vector<double>> matrix;

class RowOp {
public:
    int mulrow = 0;
    double mulconst = 0.0;
    int addto = 0;
    
    RowOp() {}
    RowOp(int mr, double mc, int at) {
        this->mulrow = mr;
        this->mulconst = mc;
        this->addto = at;
    }
};

vector<double> mul_row(vector<double> &row, double c) {
    vector<double> ans(row);
    for (int i = 0; i < ans.size(); i++) {
        ans[i] *= c;
    }
    return ans;
}

vector<double> add_row(vector<double> &row1, vector<double> &row2) {
    vector<double> ans(row1);
    for (int i = 0; i < ans.size(); i++) {
        ans[i] += row2[i];
    }
    return ans;
}

int main()
{
    int N;
    cin >> N;
    
    matrix A(N, vector<double>(N));
    matrix L(A);
    vector<RowOp> operations;
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cin >> A[i][j];
        }
        L[i][i] = 1.0;
    }
    
    bool decomposable = true;
    for (int i = 0; i < N - 1; i++) {
        if (A[i][i] == 0.0) {
            decomposable = false;
            break;
        }
        
        if (A[i + 1][i] != 0.0) {
            double coeff = -A[i + 1][i] / A[i][i];
            operations.push_back(RowOp(i, -coeff, i + 1));
            
            vector<double> r = mul_row(A[i], coeff);
            A[i + 1] = add_row(A[i + 1], r);
        }
    }
    
    if (decomposable && A[N - 1][N - 1] == 0.0) {
        decomposable = false;
    }
    
    if (!decomposable) {
        cout << -1;
        return 0;
    }
    
    for (int i = operations.size() - 1; i >= 0; i--) {
        RowOp op = operations[i];
        vector<double> r = mul_row(L[op.mulrow], op.mulconst);
        L[op.addto] = add_row(L[op.addto], r);
    }
    
    cout << fixed;
    cout.precision(3);
    
    for (auto v: L) {
        for (auto x: v) {
            cout << x << " ";
        }
        cout << "\n";
    }
    
    for (auto v: A) {
        for (auto x: v) {
            cout << x << " ";
        }
        cout << "\n";
    }

    return 0;
}
