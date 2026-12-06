// BOJ 2740 - 행렬 곱셈
// 난이도: Silver V
// 푼 날짜: 2022-04-07
// https://www.acmicpc.net/problem/2740

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <string>
#include <cassert>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

int main(void) {
	int N, M, K;
	cin >> N >> M;

	vector<vector<int>> M1;
	for (int i = 0; i < N; i++) {
		M1.push_back(vector<int>(M));
		for (int j = 0; j < M; j++) {
			cin >> M1[i][j];
		}
	}

	cin >> M >> K;
	vector<vector<int>> M2;
	for (int i = 0; i < M; i++) {
		M2.push_back(vector<int>(K));
		for (int j = 0; j < K; j++) {
			cin >> M2[i][j];
		}
	}

	vector<vector<int>> M3;
	for (int i = 0; i < N; i++) {
		M3.push_back(vector<int>(K));
		for (int j = 0; j < K; j++) {
			for (int k = 0; k < M; k++) {
				 M3[i][j] += M1[i][k] * M2[k][j];
			}

		}
	}

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < K; j++) {
			cout << M3[i][j] << " ";
		}
		cout << "\n";
	}

}
