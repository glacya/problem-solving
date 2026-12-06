// BOJ 4673 - 셀프 넘버
// 난이도: Silver V
// 푼 날짜: 2021-02-21
// https://www.acmicpc.net/problem/4673

#include <iostream>

using namespace std;

int nextnum(int n) {
	int d1 = n / 1000;
	int d2 = (n / 100) % 10;
	int d3 = (n / 10) % 10;
	int d4 = n % 10;
	return n + d1 + d2 + d3 + d4;
}

int main(void) {
	int* passed = new int[10001];
	
	for (int i = 1; i <= 10000; i++) {
		passed[i] = 0;
	}

	for (int i = 1; i <= 10000; i++) {
		int curr = i;
		while (curr <= 10000 && !passed[curr]) {
			if (curr != i) passed[curr] = 1;
			curr = nextnum(curr);
		}
	}

	for (int i = 1; i <= 10000; i++) {
		if (!passed[i]) cout << i << endl;
	}
	delete[] passed;
}
