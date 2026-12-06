// BOJ 3009 - 네 번째 점
// 난이도: Bronze III
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/3009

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

	int x1, x2, x3, y1, y2, y3;
	cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3;

	int x4, y4;
	if (x1 == x2) x4 = x3;
	if (x2 == x3) x4 = x1;
	if (x3 == x1) x4 = x2;
	if (y1 == y2) y4 = y3;
	if (y2 == y3) y4 = y1;
	if (y3 == y1) y4 = y2;
	cout << x4 << " " << y4;
}
