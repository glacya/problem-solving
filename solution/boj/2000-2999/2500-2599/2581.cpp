// BOJ 2581 - 소수
// 난이도: Bronze II
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/2581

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

	int a, b;
	int total = 0, p_min = 0;
	cin >> a >> b;
	if (a == 1) a++;

	for (int i = a; i <= b; i++) {
		bool is_prime = true;
		for (int j = 2; j * j <= i; j++) {
			if (i % j == 0) {
				is_prime = false;
				break;
			}
		}
		if (is_prime) {
			total += i;
			if (p_min == 0) p_min = i;
		}
	}

	if (p_min == 0) cout << -1;
	else cout << total << "\n" << p_min;
}
