// BOJ 2750 - 수 정렬하기
// 난이도: Bronze II
// 푼 날짜: 2021-08-05
// https://www.acmicpc.net/problem/2750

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
	cheatkey;
	int N;
	cin >> N;
	vector<int> nums(N);

	for (int i = 0; i < N; i++) {
		cin >> nums[i];
	}
	sort(nums.begin(), nums.end());
	for (int i = 0; i < N; i++) {
		cout << nums[i] << "\n";
	}

	return 0;
}
