// BOJ 10162 - 전자레인지
// 난이도: Bronze III
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/10162

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main(void) {
	int n;
	cin >> n;

	if (n % 10) {
		cout << -1;
		return 0;
	}
	else {
		cout << n / 300 << " ";
		n = n % 300;
		cout << n / 60 << " ";
		n = n % 60;
		cout << n / 10;
		return 0;
	}
} //
