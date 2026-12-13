// BOJ 13728 - 행렬식과 GCD
// 난이도: Platinum IV
// 푼 날짜: 2023-03-27
// https://www.acmicpc.net/problem/13728

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;
typedef vector<vector<ll>> matrix;

constexpr ll prime = 1000000007;

// matrix multiply(matrix A, matrix B) {
//     matrix output(2, vector<ll>(2));
    
//     for (int i = 0; i < 2; i++) {
//         for (int j = 0; j < 2; j++) {
//             for (int k = 0; k < 2; k++) {
//                 output[i][j] = (output[i][j] + (A[i][k] * B[k][j]) % prime) % prime;
//             }
//         }
//     }
    
//     return output;
// }

// ll fib(int n) {
//     matrix output;
//     vector<ll> r1{1, 0};
//     vector<ll> r2{0, 1};
//     output.push_back(r1);
//     output.push_back(r2);
    
//     matrix frame;
//     vector<ll> r3{1, 1};
//     vector<ll> r4{1, 0};
//     frame.push_back(r3);
//     frame.push_back(r4);
    
//     int bits = n;
//     while (bits > 0) {
//         if (bits % 2) {
//             output = multiply(output, frame);
//         }
//         frame = multiply(frame, frame);
//         bits >>= 1;
//     }
    
//     return output[0][0] % prime;
// }

ll reduce(int a, int b, vector<ll> &fib) {
    auto v = minmax(a, b);
    int k = v.first;
    int n = v.second;
    
    if (k == 0 || k == 1) return 1;
    
    if (k == n) return fib[n];
    else return reduce(n % (k + 1), k, fib);
}

int main(void) {
    int N;
    cin >> N;
    
    ll s = 0;
    
    vector<ll> fib(N + 1);
    fib[0] = 1;
    fib[1] = 1;
    
    for (int i = 1; i < N; i++) {
        fib[i + 1] = (fib[i] + fib[i - 1]) % prime;
    }
    
    for (int i = 1; i <= N; i++) {
        s = (s + reduce(i, N, fib) % prime) % prime;
    }
    
    cout << s;
    
    return 0;
}
