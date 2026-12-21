// BOJ 20540 - 연길이의 이상형
// 난이도: Bronze III
// 푼 날짜: 2021-02-21
// https://www.acmicpc.net/problem/20540

#include <iostream>
#include <vector>

using namespace std;

int main(void) {
	char trait[5];
	cin >> trait;

	if (trait[0] == 'I') trait[0] = 'E';
	else trait[0] = 'I';

	if (trait[1] == 'S') trait[1] = 'N';
	else trait[1] = 'S';

	if (trait[2] == 'T') trait[2] = 'F';
	else trait[2] = 'T';

	if (trait[3] == 'J') trait[3] = 'P';
	else trait[3] = 'J';

	cout << trait;
}
// 20540
