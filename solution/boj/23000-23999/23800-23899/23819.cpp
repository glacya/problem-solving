// BOJ 23819 - 묻고 더블로 마셔
// 난이도: Gold I
// 푼 날짜: 2023-05-04
// https://www.acmicpc.net/problem/23819

#include <iostream>
#include <vector>

using namespace std;
typedef long long ll;
typedef vector<vector<ll>> matrix;

matrix mul(matrix &mat1, matrix &mat2, ll k, ll mod) {
    matrix output(k, vector<ll>(k, 0));
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            for (int m = 0; m < k; m++) {
                ll cal = (mat1[i][m] * mat2[m][j]) % mod;
                output[i][j] = (output[i][j] + cal) % mod;
            }
        }
    }
    return output;
}

int main() {
    ll n, k, p;
    cin >> n >> k;
    
    matrix coeff(k, vector<ll>(k, 0));
    matrix result(k, vector<ll>(k, 0));
    
    vector<ll> a(k);
    vector<ll> b(k);
    
    for (int i = 0; i < k; i++) {
        cin >> a[i];
    }
    cin >> p;
    
    b[k - 1] = a[k - 1];
    for (int i = k - 2; i >= 0; i--) {
        b[i] = (b[i + 1] + a[i]) % p; 
    }
    
    for (int i = 0; i < k; i++) {
        if (i == 0) {
            for (int j = 0; j < k; j++) {
                coeff[j][i] = 1;
            }
        }
        else {
            coeff[i - 1][i] = 1;
        }
        result[i][i] = 1;
    }
    
    ll power = n - k - 1;
    matrix frame(coeff);
    
    while (power > 0) {
        if (power % 2) result = mul(result, frame, k, p);
        frame = mul(frame, frame, k, p);
        power /= 2;
    }
    
    ll total = 0;
    for (int i = 0; i < k; i++) {
        total += (b[i] * result[0][i]) % p;
        total %= p;
    }
    
    cout << total;
    
    return 0;
}
