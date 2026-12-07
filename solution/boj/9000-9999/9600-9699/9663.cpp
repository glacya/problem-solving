// BOJ 9663 - N-Queen
// 난이도: Gold IV
// 푼 날짜: 2021-06-30
// https://www.acmicpc.net/problem/9663

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <cmath>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;


int queencount = 0;

void track(vector<int>& current, int count, int N) {
	if (count == N) {
		queencount++;
		return;
	}
	for (int i = 0; i < N; i++) {
		bool ok = true;
		for (int j = 0; j < count; j++) {
			if (current[j] == i) {
				ok = false;
				break;
			}
			if (abs(j - count) == abs(current[j] - i)) {
				ok = false;
				break;
			}
		}
		if (ok) {
			current[count] = i;
			track(current, count + 1, N);
		}
	}

}

int main(void) {
	cheatkey;
	int N;
	cin >> N;

	vector<int> v(N, 0);

	track(v, 0, N);
	cout << queencount;

	return 0;
}
