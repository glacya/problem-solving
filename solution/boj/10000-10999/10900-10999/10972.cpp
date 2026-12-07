// BOJ 10972 - 다음 순열
// 난이도: Silver III
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/10972

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main(void) {
	int n, lastinc = -1, save;
	cin >> n; 
	bool* dir = new bool[n - 1]();
	int* perm = new int[n];

	for (int i = 0; i < n; i++) {
		cin >> perm[i];
	}
	for (int i = 0; i < n - 1; i++) {
		if (perm[i + 1] > perm[i]) lastinc = i;
	}

	if (lastinc < 0) {
		cout << -1;
		return 0;
	}
	save = perm[lastinc];
	sort(perm + lastinc, perm + n);

	for (int i = lastinc; i < n; i++) {
		if (perm[i] > save) {
			int mid = perm[lastinc];
			perm[lastinc] = perm[i];
			perm[i] = mid;
			sort(perm + lastinc + 1, perm + n);
			break;
		}
	}
	
	for (int i = 0; i < n; i++) {
		cout << perm[i] << " ";
	}

	delete[] dir;
	delete[] perm;
	return 0;
} // 10972
