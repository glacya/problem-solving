// BOJ 16928 - 뱀과 사다리 게임
// 난이도: Gold V
// 푼 날짜: 2021-06-20
// https://www.acmicpc.net/problem/16928

#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <algorithm>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int L, S, level = 0;
	cin >> L >> S;
	queue<int> q;

	bool** edge = new bool* [100];
	bool* visited = new bool[100];

	for (int i = 0; i < 100; i++) {
		edge[i] = new bool[100]();
		visited[i] = 0;
		for (int j = 1; j <= 6; j++) {
			if (i + j < 100) {
				edge[i][i + j] = 1;
			}
			else break;
		}
	}
	for (int i = 0; i < L + S; i++) {
		int start, end;
		cin >> start >> end;
		for (int j = 0; j < 100; j++) {
			if (edge[j][start - 1] == 1) {
				edge[j][end - 1] = 1;
				edge[j][start - 1] = 0;
			}
		}
	}

	visited[0] = 1;
	q.push(0);
	
	while (!q.empty()) {
		unsigned qsize = q.size();
		level++;
		for (unsigned i = 0; i < qsize; i++) {
			int f = q.front();
			if (f == 99) {
				goto Out;
			}
			for (int j = 0; j < 100; j++) {
				if ((!visited[j]) && (edge[f][j])) {
					q.push(j);
					visited[j] = 1;
				}
			}
			q.pop();
		}
	}
Out:
	cout << level - 1;
	for (int i = 0; i < 100; i++) {
		delete[] edge[i];
	}
	delete[] edge;
	delete[] visited;

	return 0;
}
