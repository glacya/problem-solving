// BOJ 15649 - N과 M (1)
// 난이도: Silver III
// 푼 날짜: 2022-03-30
// https://www.acmicpc.net/problem/15649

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

void backtrack(vector<int> current, int total, int left) {
	if (left == 0) {
		for (int x : current) {
			cout << x << " ";
		}
		cout << "\n";
	}
	else {
		for (int i = 1; i <= total; i++) {
			vector<int> now = current;
			bool skip = false;
			for (int x : current) {
				if (x == i) {
					skip = true;
					break;
				}
			}
			if (!skip) {
				now.push_back(i);
				backtrack(now, total, left - 1);
			}
		}
	}
}

int main(void) {
	cheatkey;

	int N, M;
	cin >> N >> M;
	vector<int> v;

	backtrack(v, N, M);
}
