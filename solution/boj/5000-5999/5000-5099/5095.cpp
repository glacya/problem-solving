// BOJ 5095 - Matrix Powers
// 난이도: Gold IV
// 푼 날짜: 2023-03-27
// https://www.acmicpc.net/problem/5095

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;
typedef vector<vector<ll>> matrix;

matrix multiply(matrix A, matrix B, int M) {
    int N = A.size();
    matrix output(N, vector<ll>(N));
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                output[i][j] = (output[i][j] + (A[i][k] * B[k][j]) % M) % M;
            }
        }
    }
    
    return output;
}

int main(void) {
    ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
    while (1) {
        int N, M, P;
        cin >> N >> M >> P;
        
        if (N == 0 && M == 0 && P == 0) break;
        
        matrix output;
        for (int i = 0; i < N; i++) {
            vector<ll> row(N, 0);
            row[i] = 1;
            output.push_back(row);
        }
        
        matrix frame;
        for (int i = 0; i < N; i++) {
            vector<ll> row(N);
            
            for (int j = 0; j < N; j++) {
                cin >> row[j];
            }
            frame.push_back(row);
        }
        
        int bits = P;
        while (bits > 0) {
            if (bits % 2) {
                output = multiply(output, frame, M);
            }
            frame = multiply(frame, frame, M);
            bits >>= 1;
        }
        
        for (auto row: output) {
            for (ll entry: row) {
                cout << entry << " ";
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    return 0;
}
