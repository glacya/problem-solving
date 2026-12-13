// BOJ 11659 - 구간 합 구하기 4
// 난이도: Silver III
// 푼 날짜: 2021-06-19
// https://www.acmicpc.net/problem/11659

#include <iostream>
#include <string>
#include <cstdint>
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/


using namespace std;

int main(void) {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	int m, n;
	cin >> m >> n;
	int* sum = new int[m + 1];
	sum[0] = 0;

	for (int i = 1; i <= m; i++) {
		int k;
		cin >> k;
		sum[i] = sum[i - 1] + k;
	}

	for (int i = 0; i < n; i++) {
		int l, r;
		cin >> l >> r;
		cout << sum[r] - sum[l - 1] << "\n";
	}

	delete[] sum;

	return 0;
}
