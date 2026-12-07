// BOJ 10844 - 쉬운 계단 수
// 난이도: Silver I
// 푼 날짜: 2022-02-17
// https://www.acmicpc.net/problem/10844

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <string>
#include <cassert>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

int main(void) {
	cheatkey;

	ll first[10], second[10] = {};
	int N;
	cin >> N;

	first[0] = 0;
	for (int i = 1; i < 10; i++) {
		first[i] = 1;
	}
	
	for (int i = 0; i < N - 1; i++) {
		for (int j = 0; j < 10; j++) {
			if (j != 0) {
				second[j - 1] += first[j];
			}
			if (j != 9) {
				second[j + 1] += first[j];
			}
		}
		for (int j = 0; j < 10; j++) {
			first[j] = second[j] % 1000000000;
			second[j] = 0;
		}
	}

	ll sum = 0;
	for (int i = 0; i < 10; i++) {
		sum += first[i];
		sum = sum % 1000000000;
	}
	cout << sum;
	
}
