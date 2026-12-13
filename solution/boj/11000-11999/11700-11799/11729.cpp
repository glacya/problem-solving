// BOJ 11729 - 하노이 탑 이동 순서
// 난이도: Gold V
// 푼 날짜: 2022-03-30
// https://www.acmicpc.net/problem/11729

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

void hanoi(int a, int b, int level) {
	if (level == 1) {
		std::cout << a << " " << b << "\n";
	}
	else {
		hanoi(a, 6 - a - b, level - 1);
		std::cout << a << " " << b << "\n";
		hanoi(6 - a - b, b, level - 1);
	}
}

int main(void) {
	cheatkey;

	int N;
	cin >> N;

	std::cout << ((1 << N) - 1) << "\n";
	hanoi(1, 3, N);
	
}
