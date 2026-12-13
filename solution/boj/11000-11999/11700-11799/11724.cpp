// BOJ 11724 - 연결 요소의 개수
// 난이도: Silver II
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/11724

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main(void) {
	int n, k, count = 0;
	cin >> n >> k;
	bool* visited = new bool[n + 1]();
	vector<vector<int>> edge(n + 1, vector<int>());
	queue<int> q;

	for (int i = 0; i < k; i++) {
		int v1, v2;
		cin >> v1 >> v2;
		edge[v1].push_back(v2);
		edge[v2].push_back(v1);
	}

	k = 1;
	while (k <= n) {
		if (!visited[k]) {
			q.push(k);
			visited[k] = true;
			while (q.size()) {
				int d = q.front();
				for (unsigned e = 0; e < edge[d].size(); e++) {
					int m = edge[d][e];
					if (!visited[m]) {
						q.push(m);
						visited[m] = true;
					}
				}
				q.pop();
			}
			count++;
		}
		k++;
	}
	cout << count;
	delete[] visited;
	return 0;
} //
