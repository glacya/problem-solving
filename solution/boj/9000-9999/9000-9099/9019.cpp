// BOJ 9019 - DSLR
// 난이도: Gold IV
// 푼 날짜: 2021-02-28
// https://www.acmicpc.net/problem/9019

#define _CRT_SECURE_NO_WARNINGS // scanf 사용가능

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

/* 마법의 주문
ios_base::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

struct vertex {
	int value;
	string operation;

	vertex(int v, string s) {
		this->value = v;
		this->operation = s;
	}
};

int main(void) {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int testcase;
	cin >> testcase;
	string op[4] = { "D", "S", "L", "R" };

	for (int i = 0; i < testcase; i++) {
		int start, destination;
		cin >> start >> destination;
		bool* visited = new bool[10000]();
		queue<vertex> q;

		q.push(vertex(start, ""));
		visited[start] = 1;
		while (1) {
			vertex target = q.front();
			int neigh[4];
			neigh[0] = target.value * 2 % 10000;
			neigh[1] = target.value - 1 + 10000 * !target.value;
			neigh[2] = target.value % 1000 * 10 + target.value / 1000;
			neigh[3] = target.value / 10 + target.value % 10 * 1000;
			for (int j = 0; j < 4; j++) {
				if (!visited[neigh[j]]) {
					visited[neigh[j]] = 1;
					q.push(vertex(neigh[j], target.operation + op[j]));
				}
				if (neigh[j] == destination) goto LOOPOUT;
			}
			q.pop();
		}
	LOOPOUT:
		cout << q.back().operation << "\n";
		delete[] visited;
	}

	return 0;
} // 9019
