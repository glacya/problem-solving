// BOJ 13246 - 행렬 제곱의 합
// 난이도: Gold I
// 푼 날짜: 2023-05-13
// https://www.acmicpc.net/problem/13246

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;
typedef vector<vector<int>> matrix;

int mod = 1000;

matrix iden(int n) {
    matrix output(n, vector<int>(n));
    
    for (int i = 0; i < n; i++) {
        output[i][i] = 1;
    }
    
    return output;
}

matrix mul(matrix &m1, matrix &m2, int n) {
    matrix out(n, vector<int>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                out[i][j] += m1[i][k] * m2[k][j];
                out[i][j] %= mod;
            }
        }
    }
    
    return out;
}

matrix add(matrix &m1, matrix &m2, int n) {
    matrix out(n, vector<int>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            out[i][j] = m1[i][j] + m2[i][j];
            out[i][j] %= mod;
        }
    }
    
    return out;
}

matrix power(matrix &m, ll x, int n) {
    matrix res = iden(n);
    matrix a(m);
    while (x > 0) {
        if (x % 2) res = mul(res, a, n);
        a = mul(a, a, n);
        
        x /= 2;
    }
    return res;
}



matrix rec_ans(matrix &m, ll count, int n) {
    if (count == 1) return m;
    
    if (count % 2) {
        matrix m1 = rec_ans(m, count - 1, n);
        matrix m2 = power(m, count, n);
        return add(m1, m2, n);
    }
    else {
        matrix m1 = rec_ans(m, count / 2, n);
        matrix m2 = power(m, count / 2, n);
        matrix m3 = mul(m1, m2, n);
        return add(m1, m3, n);
    }
}

int main() {
    int n;
    ll b;
    cin >> n >> b;
    
    matrix a(n, vector<int>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
            a[i][j] %= mod;
        }
    }
    
    matrix answer = rec_ans(a, b, n);
    for (auto v: answer) {
        for (int x: v) {
            cout << x << " ";
        }
        cout << "\n";
    }

    return 0;
}
