// BOJ 3828 - 잘못된 계산
// 난이도: Platinum V
// 푼 날짜: 2023-05-31
// https://www.acmicpc.net/problem/3828

#include <iostream>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
typedef vector<vector<double>> matrix;

vector<double> add_row(vector<double> &r1, vector<double> &r2) {
    vector<double> output(r1);
    for (int i = 0; i < r2.size(); i++) {
        output[i] += r2[i];
    }
    return output;
}

vector<double> mul_scalar(vector<double> &r, double scalar) {
    vector<double> output(r);
    for (int i = 0; i < r.size(); i++) {
        output[i] *= scalar;
    }
    return output;
}

vector<double> make_row(double value, int columns) {
    vector<double> row;
    double v = 1.0;
    for (int i = 0; i < columns; i++) {
        row.push_back(v);
        v *= value;
    }
    return row;
}

int mod(int y, int p) {
    return (y + p) % p;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    while (1) {
        int d;
        cin >> d;
        if (d == 0) break;
        
        vector<double> f(d + 3);
        for (int i = 0; i < d + 3; i++) {
            double x;
            cin >> x;
            f[i] = x;
        }
        
        int answer = -1;
        for (int i = 0; i < d + 3; i++) {
            // cout << "\nTesting entry " << i << "\n"; 
            matrix aug_mat;
            for (int j = 1; j <= d + 1; j++) {
                int index = mod(i + j, d + 3);
                
                vector<double> row = make_row((double) index, d + 1);
                row.push_back(f[index]);
                aug_mat.push_back(row);
            }
            
            // Gaussian Elimination
            for (int j = 0; j < d + 1; j++) {
                if (aug_mat[j][j] == 0.0) continue;
                vector<double> normalized = mul_scalar(aug_mat[j], 1.0 / aug_mat[j][j]);
                aug_mat[j] = normalized;
                
                for (int k = j + 1; k < d + 1; k++) {
                    if (aug_mat[k][j] != 0.0) {
                        vector<double> mul_j = mul_scalar(aug_mat[j], -aug_mat[k][j]);
                        vector<double> add_s = add_row(mul_j, aug_mat[k]);
                        aug_mat[k] = add_s;
                    }
                }
            }
            
            // Back Substitution
            for (int j = d; j >= 0; j--) {
                for (int k = j - 1; k >= 0; k--) {
                    vector<double> mul_j = mul_scalar(aug_mat[j], -aug_mat[k][j]);
                    vector<double> add_s = add_row(mul_j, aug_mat[k]);
                    aug_mat[k] = add_s;
                }
            }
            
            // cout << "RREF of augmented matrix\n";
            // for (auto v: aug_mat) {
            //     for (auto x: v) {
            //         cout << x << " ";
            //     }
            //     cout << "\n";
            // }
            
            vector<double> coeffs;
            for (int j = 0; j < d + 1; j++) {
                coeffs.push_back(aug_mat[j][d + 1]);
            }
            
            int i1 = mod(i - 1, d + 3);
            int i2 = mod(i, d + 3);
            vector<double> r1 = make_row((double) i1, d + 1);
            vector<double> r2 = make_row((double) i2, d + 1);
            double r1_real = f[i1];
            double r2_real = f[i2];
            
            double r1_cal = 0.0;
            double r2_cal = 0.0;
            for (int j = 0; j < d + 1; j++) {
                r1_cal += r1[j] * coeffs[j];
                r2_cal += r2[j] * coeffs[j];
            }
            
            // cout << "Calculating skipped entries with index " << i1 << ", " << i2 << "\n";
            // cout << "\t" << r1_cal << " " << r2_cal << "\n";
            
            double e1 = abs(r1_real - r1_cal);
            double e2 = abs(r2_real - r2_cal);
            // cout << "Calculating errors:\n";
            // cout << "\t" << e1 << " " << e2 << "\n";
            
            if (max(e1, e2) >= 0.8 && min(e1, e2) < 1e-3) {
                if (e1 < e2) answer = i2;
                else answer = i1;
            }
        }
        // cout << "ANSWER IS... ";
        cout << answer << "\n";
    }

    return 0;
}
