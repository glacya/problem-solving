// BOJ 4948 - 베르트랑 공준
// 난이도: Silver II
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/4948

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

	while (1) {

		int a;
		int count = 0;
		cin >> a;

		if (a == 0) break;

		for (int i = a + 1; i <= 2 * a; i++) {
			if (i == 1) continue;
			bool is_prime = true;
			for (int j = 2; j * j <= i; j++) {
				if (i % j == 0) {
					is_prime = false;
					break;
				}
			}
			if (is_prime) {
				count++;
			}
		}

		cout << count << "\n";
	}
}
