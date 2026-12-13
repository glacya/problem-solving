// BOJ 11726 - 2×n 타일링
// 난이도: Silver III
// 푼 날짜: 2021-02-23
// https://www.acmicpc.net/problem/11726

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

	for (int i = 1; i < n; i++) {
		num.push_back((num[i] + num[i - 1]) % 10007);
	}
	cout << num[n];

	return 0;
}
