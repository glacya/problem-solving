// BOJ 2748 - 피보나치 수 2
// 난이도: Bronze I
// 푼 날짜: 2021-02-23
// https://www.acmicpc.net/problem/2748

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(void) {
	int n;
	cin >> n;
	vector<long long> num;

	num.push_back(1);
	num.push_back(1);

	for (int i = 0; i < n; i++) {
		num.push_back((num[i + 1] + num[i]));
	}
	cout << num[n - 1];

	return 0;
}
