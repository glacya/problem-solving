// BOJ 2525 - 오븐 시계
// 난이도: Bronze III
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/2525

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

	int h, m, time;
	int a, b;

	cin >> h >> m >> time;
	
	a = h;
	b = m + time;

	if (b >= 60) {
		a += b / 60;
		b = b % 60;
	}
	if (a >= 24) {
		a = a % 24;
	}

	cout << a << " " << b;
}
