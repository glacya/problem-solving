// BOJ 6064 - 카잉 달력
// 난이도: Silver I
// 푼 날짜: 2021-06-19
// https://www.acmicpc.net/problem/6064

#include <iostream>
#include <string>
#include <cstdint>
#include <algorithm>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int gcd(int a, int b) {
	if (b == 1) return 1;
	else if (b == 0) return a;
	else return gcd(b, a % b);
}

int main(void) {
	int T;
	scanf("%d", &T);

	for (int i = 0; i < T; i++) {
		int M, N, x, y;
		scanf("%d %d %d %d", &M, &N, &x, &y);
		bool next = 1;

		int lcm = M * N / gcd((M > N) ? M : N, (M < N) ? M : N);

		for (int j = 0; j < lcm / N; j++) {
			if ((y + j * N) % M == (x % M)) {
				printf("%d\n", y + j * N);
				next = 0;
				break;
			}
		}
		if (next) printf("-1\n");
	}

	return 0;
}
