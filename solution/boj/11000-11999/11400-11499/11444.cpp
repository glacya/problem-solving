// BOJ 11444 - 피보나치 수 6
// 난이도: Gold II
// 푼 날짜: 2021-06-30
// https://www.acmicpc.net/problem/11444

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <cmath>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;
typedef vector<vector<ll>> matrix;

#define QUOTIENT 1000000007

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
	cheatkey;

	ll N;
	cin >> N;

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
	cout << result[1];

	return 0;
}
