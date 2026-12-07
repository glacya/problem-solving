// BOJ 11047 - 동전 0
// 난이도: Silver IV
// 푼 날짜: 2021-02-18
// https://www.acmicpc.net/problem/11047

#include <iostream>

using namespace std;

int main(void) {
	int n, value;
	cin >> n >> value;
	int* coins = new int[n];
	int num = 0;
	int* current;
	
	for (int i = 0; i < n; i++) {
		cin >> coins[n - 1 - i];
	}
	current = coins;

	while (value) {
		while (*current > value) current++;
		value -= *current;
		num++;
	}
	cout << num;
}
