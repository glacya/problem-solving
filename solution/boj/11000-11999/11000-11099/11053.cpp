// BOJ 11053 - 가장 긴 증가하는 부분 수열
// 난이도: Silver II
// 푼 날짜: 2021-06-21
// https://www.acmicpc.net/problem/11053

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int N;
	vector<int> dp;		// (length of sequence, the largest value of sequence)
	vector<int> seq;
	int max = 0;

	cin >> N;
	for (int i = 0; i < N; i++) {
		int v;
		cin >> v;
		seq.push_back(v);
	}

	dp.push_back(1);
	for (int i = 1; i < N; i++) {
		int maxlen = 0;
		for (int j = 0; j < i; j++) {
			if ((seq[j] < seq[i]) && (dp[j] > maxlen)) {
				maxlen = dp[j];
			}
		}
		dp.push_back(maxlen + 1);
	}
	for (int i = 0; i < N; i++) {
		if (dp[i] > max) max = dp[i];
	}
	cout << max;
	

	return 0;
}
