// BOJ 9461 - 파도반 수열
// 난이도: Silver III
// 푼 날짜: 2021-03-05
// https://www.acmicpc.net/problem/9461

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int testcase;
	cin >> testcase;

	for (int i = 0; i < testcase; i++) {
		int n;
		cin >> n;
		long long ha[100] = {1, 1, 1, 2, 2};

		for (int j = 5; j < n; j++) {
			ha[j] = ha[j - 5] + ha[j - 1];
		}

		cout << ha[n - 1] << "\n";
	}

	return 0;
}
