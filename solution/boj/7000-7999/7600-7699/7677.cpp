// BOJ 7677 - 피보나치
// 난이도: Gold II
// 푼 날짜: 2023-03-29
// https://www.acmicpc.net/problem/7677

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
typedef vector<vector<ll>> matrix;

#define QUOTIENT 10000

matrix mult(matrix& m1, matrix &m2) {
	matrix out(2, vector<ll>(2, 0));

	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			for (int k = 0; k < 2; k++) {
				out[i][j] += (m1[i][k] * m2[k][j]);
			}
			out[i][j] %= QUOTIENT;
		}
	}
	return out;
}

int main(void) {
    while (1) {
        ll N;
	    cin >> N;
	    
	    if (N == -1) break;

    	matrix base = { {1, 1}, {1, 0} };
    	matrix acc = { {1, 0}, {0 ,1} };
    	vector<ll> result = { 1, 0 };
    
    	while (N) {
    		if (N & 1) {
    			acc = mult(acc, base);
    		}
    		base = mult(base, base);
    		N = N >> 1;
    	}

	    result[1] = (result[0] * acc[0][1] + result[1] * acc[1][1]) % QUOTIENT;
	    cout << result[1] << "\n";
    }

	return 0;
}
