// BOJ 2877 - 4와 7 (SRETAN)
// 난이도: Gold V
// 푼 날짜: 2021-02-22
// https://www.acmicpc.net/problem/2877

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main(void) {
	int k, check = 1;
	cin >> k;

	while (k > (1 << check)) {
		k -= (1 << check);
		check++;
	}

	for (int i = check - 1; i >= 0; i--) {
		if ((1 << i) & (k - 1)) {
			cout << "7";
		}
		else if (check) {
			cout << "4";
		}
	}
	return 0;
}
