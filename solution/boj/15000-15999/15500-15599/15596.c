// BOJ 15596 - 정수 N개의 합
// 난이도: Bronze II
// 푼 날짜: 2021-02-21
// https://www.acmicpc.net/problem/15596

long long sum(int *a, int n) {
	long long sum = 0;
	for (int i = 0; i < n; i++) {
		sum += a[i];
	}
	return sum;
}
