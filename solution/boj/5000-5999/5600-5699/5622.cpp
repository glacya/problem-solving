// BOJ 5622 - 다이얼
// 난이도: Bronze II
// 푼 날짜: 2021-08-04
// https://www.acmicpc.net/problem/5622

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <cmath>
#include <cstring>
#include <cassert>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

int main(void) {
	char str[16];
	cin >> str;
	int time = 0;

	for (int i = 0; i < (int)strlen(str); i++) {
		if (str[i] >= 'Z') str[i]--;
		if (str[i] >= 'S') str[i]--;
		time += ((int)(str[i] - 'A') / 3 + 3);
	}
	cout << time;
}
