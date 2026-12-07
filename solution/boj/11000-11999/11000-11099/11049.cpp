// BOJ 11049 - 행렬 곱셈 순서
// 난이도: Gold III
// 푼 날짜: 2021-02-23
// https://www.acmicpc.net/problem/11049

#include <iostream>

using namespace std;

struct matrix {
	int row = 0;
	int col = 0;

	matrix() {

	}
	matrix(int row, int col) {
		this->row = row;
		this->col = col;
	}
};

int min(int row, int col, int** dp, matrix* mat) {
	int value = dp[row][row] + dp[row + 1][col] + mat[row].row * mat[row + 1].row * mat[col].col;

	for (int i = 0; i < col - row; i++) {
		int nv = dp[row][row + i] + dp[row + i + 1][col] + mat[row].row * mat[row + i + 1].row * mat[col].col;
		if (nv < value) value = nv;
	}
	return value;
}

int main(void) {
	int n;
	cin >> n;
	int** dp = new int* [n];
	matrix* mat = new matrix[n];

	for (int i = 0; i < n; i++) { // allocate
		dp[i] = new int[n];
		for (int j = 0; j < n; j++) {
			dp[i][j] = 0;
		}
	}

	for (int i = 0; i < n; i++) { // get matrix info
		int r, c;
		cin >> r >> c;
		mat[i] = matrix(r, c);
	}

	for (int i = 1; i < n; i++) { // dp
		for (int j = 0; j < n - i; j++) {
			int row = j, col = j + i;
			dp[row][col] = min(row, col, dp, mat);
		}
	}
	cout << dp[0][n - 1];

	for (int i = 0; i < n; i++) { // free
		delete[] dp[i];
	}
	delete[] dp;
	return 0;

} // 11049
