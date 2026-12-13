// BOJ 11723 - 집합
// 난이도: Silver V
// 푼 날짜: 2021-02-26
// https://www.acmicpc.net/problem/11723

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <cstring>

using namespace std;

int main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int n;
	bool set[21] = {};
	cin >> n;

	for (int i = 0; i < n; i++) {
		string op;
		int num;
		cin >> op;

		if (op == "add") {
			cin >> num;
			set[num] = 1;
		}
		else if (op == "remove") {
			cin >> num;
			set[num] = 0;
		}
		else if (op == "check") {
			cin >> num;
			cout << set[num] << "\n";
		}
		else if (op == "toggle") {
			cin >> num;
			set[num] = set[num] ^ 1;
		}
		else if (op == "all") {
			memset(set + 1, true, 20);
		}
		else {
			memset(set + 1, false, 20);
		}
	}

	return 0;
} // 11723
