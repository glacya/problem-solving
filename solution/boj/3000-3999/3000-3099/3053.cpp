// BOJ 3053 - 택시 기하학
// 난이도: Bronze III
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/3053

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <string>
#include <cmath>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

int main(void) {
	cheatkey;

	int radius;
	cin >> radius;

	const long double pi = 3.14159265358979;
	long double rad = (long double) radius;
	cout.precision(20);
	cout << rad * rad * pi << "\n";
	cout << (long double) (rad * rad * 2);
}
