// BOJ 9184 - 신나는 함수 실행
// 난이도: Silver II
// 푼 날짜: 2022-02-17
// https://www.acmicpc.net/problem/9184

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

int rec(std::vector<std::vector<std::vector<int>>>& dp, int a, int b, int c) {
	if (a <= 0 || b <= 0 || c <= 0) return 1;
	else if (a > 20 || b > 20 || c > 20) return rec(dp, 20, 20, 20);
	else if (a < b && b < c) {
		if (dp[a][b][c] != 69696969) {
			return dp[a][b][c];
		}
		else {
			int x = rec(dp, a, b, c - 1) + rec(dp, a, b - 1, c - 1) - rec(dp, a, b - 1, c);
			dp[a][b][c] = x;
			return x;
		}
	}
	else {
		if (dp[a][b][c] != 69696969) {
			return dp[a][b][c];
		}
		else {
			int x = rec(dp, a - 1, b, c) + rec(dp, a - 1, b - 1, c) + rec(dp, a - 1, b, c - 1) - rec(dp, a - 1, b - 1, c - 1);
			dp[a][b][c] = x;
			return x;
		}
	}
}

int main(void) {
	//cheatkey;

	std::vector<std::vector<std::vector<int>>> dp(101, std::vector<std::vector<int>>(101, std::vector<int>(101, 69696969)));

	while (1) {
		int a, b, c;
		cin >> a >> b >> c;

		if (a == -1 && b == -1 && c == -1) break;

		int ans = rec(dp, a, b, c);
		printf("w(%d, %d, %d) = %d\n", a, b, c, ans);

	}
}
