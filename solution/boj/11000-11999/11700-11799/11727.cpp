// BOJ 11727 - 2×n 타일링 2
// 난이도: Silver III
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/11727

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main(void) {
	int n;
	cin >> n;
	vector<int> dp;
	
	dp.push_back(1);
	dp.push_back(3);

	if (n < 3) {
		cout << dp[n - 1];
		return 0;
	}

	for (int i = 2; i < n; i++) {
		dp.push_back((2 * dp[i - 2] + dp[i - 1]) % 10007);
	}
	cout << dp.back();

	return 0;
} //
