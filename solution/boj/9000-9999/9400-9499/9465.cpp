// BOJ 9465 - 스티커
// 난이도: Silver I
// 푼 날짜: 2021-06-22
// https://www.acmicpc.net/problem/9465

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

int MAX(int a, int b) {
	if (a < b) return b;
	else return a;
}

pair<int, int> max(vector<pair<int, int>> cp) {
	pair<int, int> v(0, 0);
	for (auto x : cp) {
		if (x.first > v.first) v = x;
	}
	return v;
}

int main(void) {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int T;
	cin >> T;
	
	for (int z = 0; z < T; z++) {
		int N;
		cin >> N;
		vector<int> v1, v2;
		int** dp = new int* [N + 1];
		for (int i = 0; i < N + 1; i++) {
			dp[i] = new int[2];
		}

		for (int j = 0; j < N; j++) {
			int k;
			cin >> k;
			v1.push_back(k);
		}
		for (int j = 0; j < N; j++) {
			int k;
			cin >> k;
			v2.push_back(k);
		}
		dp[0][0] = 0;
		dp[0][1] = 0;
		dp[1][0] = v1[0];
		dp[1][1] = v2[0];

		for (int i = 1; i < N; i++) {
			int d1 = MAX(dp[i - 1][1] + v1[i], dp[i][1] + v1[i]);
			int d2 = MAX(dp[i - 1][0] + v2[i], dp[i][0] + v2[i]);
			dp[i + 1][0] = d1;
			dp[i + 1][1] = d2;
		}
		cout << MAX(dp[N][0], dp[N][1]) << "\n";

		for (int i = 0; i < N + 1; i++) {
			delete[] dp[i];
		}
		delete[] dp;
	}

	return 0;
}
