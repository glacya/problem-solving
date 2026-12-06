// BOJ 2749 - 피보나치 수 3
// 난이도: Gold II
// 푼 날짜: 2023-07-15
// https://www.acmicpc.net/problem/2749

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;
typedef vector<vector<ll>> matrix;

constexpr ll mod = 1000000;

matrix mul(matrix &m1, matrix &m2) {
    matrix output(2, vector<ll>(2));
    
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 2; k++) {
                output[i][j] += m1[i][k] * m2[k][j];
                output[i][j] %= mod;
            }
        }
    }
    return output;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll N;
    cin >> N;
    N--;
    
    matrix base = {{1, 0}, {0, 1}};
    matrix frame = {{1, 1}, {1, 0}};
    
    while (N) {
        if (N % 2) base = mul(base, frame);
        
        frame = mul(frame, frame);
        N /= 2;
    }
    
    cout << (base[0][0]) % mod;

    return 0;
}
