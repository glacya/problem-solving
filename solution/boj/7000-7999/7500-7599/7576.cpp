// BOJ 7576 - 토마토
// 난이도: Gold V
// 푼 날짜: 2021-02-26
// https://www.acmicpc.net/problem/7576

#define _CRT_SECURE_NO_WARNINGS // scanf 사용가능

#include <iostream>
#include <vector>
#include <queue>

/* 마법의 주문
ios_base::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int m, n, vertex = 0, level = -1;
	cin >> m >> n;
	bool* tomato = new bool[m * n];
	queue<int> q;

	for (int i = 0; i < m * n; i++) {
		int k;
		cin >> k;
		tomato[i] = !!k;
		if (k == 0) vertex++;
		else if (k == 1) q.push(i);
	}

	while (!q.empty()) {
		unsigned qsize = q.size();
		for (unsigned i = 0; i < qsize; i++) {
			int target = q.front();
			int up = target + m;
			int down = target - m;
			int left = target - 1;
			int right = target + 1;
			if (up < m * n && !tomato[up]) {
				tomato[up] = 1;
				q.push(up);
				vertex--;
			}
			if (down >= 0 && !tomato[down]) {
				tomato[down] = 1;
				q.push(down);
				vertex--;
			}
			if (target % m != 0 && !tomato[left]) {
				tomato[left] = 1;
				q.push(left);
				vertex--;
			}
			if ((target + 1) % m > 0 && !tomato[right]) {
				tomato[right] = 1;
				q.push(right);
				vertex--;
			}
			q.pop();
		}
		level++;
	}

	if (vertex) cout << -1;
	else cout << level;
	
	delete[] tomato;
	return 0;
} // 11723
