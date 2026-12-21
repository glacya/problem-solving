// BOJ 17626 - Four Squares
// 난이도: Silver III
// 푼 날짜: 2021-02-26
// https://www.acmicpc.net/problem/17626

#define _CRT_SECURE_NO_WARNINGS // scanf 사용가능

#include <iostream>
#include <vector>
#include <string>
#include <queue>

/* 마법의 주문
ios_base::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int n;
	cin >> n;

	vector<int> nums;
	int i = 1;
	
	nums.push_back(0);
	for (int i = 1; i <= n; i++) {
		int min = nums[i - 1];
		for (int k = 1; k * k <= i; k++) {
			if (nums[i - k * k] < min) min = nums[i - k * k];
		}
		nums.push_back(min + 1);
	}
	cout << nums[n];

	return 0;
} // 17626
