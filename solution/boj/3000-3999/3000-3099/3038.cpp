// BOJ 3038 - 완전 이진 트리
// 난이도: Platinum III
// 푼 날짜: 2021-07-15
// https://www.acmicpc.net/problem/3038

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

int MAX(int a, int b) {
	if (a < b) return b;
	else return a;
}

void preorder(unordered_map<int, pair<int, int>>& M, int key) {
	cout << key << " ";
	if (M.find(key) == M.end()) return;
	else {
		preorder(M, M[key].first);
		preorder(M, M[key].second);
	}
}

int main(void) {
	cheatkey;

	int N;
	cin >> N;

	if (N == 1) {
		cout << 1;
		return 0;
	}

	unordered_map<int, pair<int, int>> M;

	for (int i = (1 << (N - 1)); i < (1 << N) - (1 << (N - 2)); i++) {
		M[(1 << N) - 1 - i] = make_pair(i, i + (1 << (N - 2)));
	}

	for (int i = N - 2; i > 0; i--) {
		int index = (1 << i) - 1;
		for (index; index >= (1 << (i - 1)); index--) {
			M[index] = make_pair(index + (1 << (i - 1)), index + (1 << i));
		}
	}

	preorder(M, 1);

	return 0;
}
