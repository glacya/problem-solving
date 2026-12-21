// BOJ 17219 - 비밀번호 찾기
// 난이도: Silver IV
// 푼 날짜: 2021-02-26
// https://www.acmicpc.net/problem/17219

#define _CRT_SECURE_NO_WARNINGS // scanf 사용가능

#include <iostream>
#include <vector>
#include <string>
#include <map>

/* 마법의 주문
ios_base::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	int infonum, targetnum;
	cin >> infonum >> targetnum;

	map<string, string> memo;

	for (int i = 0; i < infonum; i++) {
		string domain, password;
		cin >> domain >> password;

		memo.insert(pair<string, string>(domain, password));
	}

	for (int i = 0; i < targetnum; i++) {
		string domain;
		cin >> domain;

		cout << memo[domain] << "\n";
	}

	return 0;
} // 17219
