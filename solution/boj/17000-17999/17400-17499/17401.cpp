// BOJ 17401 - 일하는 세포
// 난이도: Platinum V
// 푼 날짜: 2023-09-19
// https://www.acmicpc.net/problem/17401

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9 + 7;

class Matrix {
public:
    vector<vector<ll>> inner;
    ll size;
    
    Matrix() {}
    Matrix(ll size) {
        this->size = size;
        this->inner = vector<vector<ll>>(size, vector<ll>(size));
    }
    
    void identity() {
        for (ll i = 0; i < this->size; i++) {
            this->inner[i][i] = 1;
        }
    }
    
    Matrix multiply(Matrix &m) {
        ll n = this->size;
        Matrix output(n);
        for (ll i = 0; i < n; i++) {
            for (ll j = 0; j < n; j++) {
                for (ll k = 0; k < n; k++) {
                    output.inner[i][j] += this->inner[i][k] * m.inner[k][j];
                    output.inner[i][j] %= mod;
                }
            }
        }
        return output;
    }
    
    void print() {
        ll n = this->size;
        for (ll i = 0; i < n; i++) {
            for (ll j = 0; j < n; j++) {
                cout << this->inner[i][j] << " ";
            }
            cout << "\n";
        }
    }
};

Matrix power(Matrix &mat, ll p) {
    Matrix res(mat.size);
    res.identity();
    
    Matrix fr(mat);
    
    while (p) {
        if (p % 2) res = res.multiply(fr);
        fr = fr.multiply(fr);
        p /= 2;
    }
    
    return res;
}

int main() {
    fastio;
    
    ll T, N, D;
    cin >> T >> N >> D;
    
    ll pow_x = D / T;
    ll pow_rem = D % T;
    
    Matrix pow_mat(N);
    pow_mat.identity();
    Matrix rem_mat(pow_mat);
    
    for (ll i = 1; i <= T; i++) {
        ll M;
        cin >> M;
        
        Matrix mat_ith(N);
        for (ll j = 0; j < M; j++) {
            ll u, v, c;
            cin >> u >> v >> c;
            u--;
            v--;
            
            mat_ith.inner[u][v] = c;
        }
        
        pow_mat = pow_mat.multiply(mat_ith);
        if (i == pow_rem) {
            rem_mat = pow_mat;
        }
    }
    
    Matrix base(N);
    base.identity();
    
    Matrix powered = power(pow_mat, pow_x);
    base = base.multiply(powered);
    base = base.multiply(rem_mat);
    base.print();
}
