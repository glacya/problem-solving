// BOJ 2480 - 주사위 세개
// 난이도: Bronze IV
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/2480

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

	int a, b, c;
	int ans;

	cin >> a >> b >> c;

	if (a == b && b == c) {
		ans = 10000 + a * 1000;
	}
	else if (a == b) {
		ans = 1000 + a * 100;
	}
	else if (b == c) {
		ans = 1000 + b * 100;
	}
	else if (c == a) {
		ans = 1000 + c * 100;
	}
	else {
		ans = std::max(std::max(a, b), c) * 100;
	}

	cout << ans;
}
