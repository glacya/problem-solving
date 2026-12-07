// BOJ 10870 - 피보나치 수 5
// 난이도: Bronze II
// 푼 날짜: 2021-02-23
// https://www.acmicpc.net/problem/10870

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(void) {
	int n, sum = 0;
	cin >> n;
	vector<int> num;

	num.push_back(1);
	num.push_back(1);

	for (int i = 0; i < n; i++) {
		num.push_back((num[i + 1] + num[i]));
	}
	cout << num[n - 1];

	return 0;
}
