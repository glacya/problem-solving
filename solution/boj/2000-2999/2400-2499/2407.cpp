// BOJ 2407 - 조합
// 난이도: Silver III
// 푼 날짜: 2021-06-25
// https://www.acmicpc.net/problem/2407

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <queue>
#include <cstdint>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/
#define DIGIT 1000000000000000ULL


using namespace std;

typedef long long ll;

struct LargeNum {
	uint64_t d1;
	uint64_t d2;

	LargeNum() {
		this->d1 = 0;
		this->d2 = 0;
	}
	LargeNum(uint64_t d1, uint64_t d2) {
		this->d1 = d1;
		this->d2 = d2;
	}

	LargeNum operator+(LargeNum ln) {
		uint64_t u = this->d1 + ln.d1;
		uint64_t l = this->d2 + ln.d2;
		if (l / DIGIT) {
			l = l % DIGIT;
			u++;
		}
		return LargeNum(u, l);
	}
	
};

int main(void) {
	int N, M;
	cin >> N >> M;
	
	vector<vector<LargeNum>> dp;
	for (int i = 0; i < N + 1; i++) {
		dp.push_back(vector<LargeNum>());
		for (int j = 0; j < i + 1; j++) {
			dp[i].push_back(LargeNum(0, 1));
		}
	}
	for (int i = 0; i < N + 1; i++) {
		for (int j = 1; j < i; j++) {
			dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
		}
	}
	LargeNum ans = dp[N][M];
	if (ans.d1)
		cout << ans.d1 << ans.d2;
	else cout << ans.d2;

	return 0;
}
