// BOJ 21964 - 선린인터넷고등학교 교가
// 난이도: Bronze IV
// 푼 날짜: 2021-08-04
// https://www.acmicpc.net/problem/21964

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <cmath>
#include <string>
#include <cassert>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

int main(void) {
	int N;
	cin >> N;
	char* str = new char[N];
	cin >> str;

	cout << str + N - 5;
	delete[] str;
}
