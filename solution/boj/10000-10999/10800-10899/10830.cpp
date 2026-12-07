// BOJ 10830 - 행렬 제곱
// 난이도: Gold IV
// 푼 날짜: 2021-06-22
// https://www.acmicpc.net/problem/10830

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <queue>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/


using namespace std;

typedef long long ll;

typedef vector<vector<int>> vv;

vv mult(vv &v1, vv &v2, int N) {
	vv out(N, vector<int>(N));
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			int sum = 0;
			for (int k = 0; k < N; k++) {
				sum += v1[i][k] * v2[k][j];
			}
			out[i][j] = sum % 1000;
		}
	}
	return out;
}

int main(void) {
	int N;
	ll power;
	cin >> N >> power;
	vv base, result;

	for (int i = 0; i < N; i++) {
		base.push_back(vector<int>());
		result.push_back(vector<int>());
		for (int j = 0; j < N; j++) {
			int x;
			cin >> x;
			base[i].push_back(x);
			if (i == j) result[i].push_back(1);
			else result[i].push_back(0);
		}
	}

	while (power) {
		if (power & 1) {
			result = mult(base, result, N);
		}
		base = mult(base, base, N);
		power >>= 1;
	}

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			cout << result[i][j] << " ";
		}
		cout << endl;
	}

	return 0;
}
