// BOJ 2579 - 계단 오르기
// 난이도: Silver III
// 푼 날짜: 2021-02-28
// https://www.acmicpc.net/problem/2579

#define _CRT_SECURE_NO_WARNINGS // scanf 사용가능

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

/* 마법의 주문
ios_base::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

struct maxx {
	int distmax;
	int amax;

	maxx() {
		this->distmax = 0;
		this->amax = 0;
	}
	maxx(int d, int a) {
		this->distmax = d;
		this->amax = a;
	}
};

int main(void) {
	int n;
	cin >> n;

	int* stair = new int[301];
	maxx* sum = new maxx[301];

	stair[0] = 0;
	stair[1] = 0;
	stair[2] = 0;
	stair[3] = 0;
	for (int i = 1; i <= n; i++) {
		cin >> stair[i];
	}
	sum[0] = maxx(0, 0);
	sum[1] = maxx(stair[1], stair[1]);
	sum[2] = maxx(stair[2], stair[1] + stair[2]);

	if (n > 2) {
		for (int i = 3; i <= n; i++) {
			int c1, c2, allmax;
			c1 = sum[i - 2].amax + stair[i];
			c2 = sum[i - 1].distmax + stair[i];
			allmax = c1;
			if (c2 > allmax) allmax = c2;
			sum[i] = maxx(c1, allmax);
		}
	}
	cout << sum[n].amax;
	delete[] stair, sum;
	return 0;
}
// 2579
