// BOJ 2606 - 바이러스
// 난이도: Silver III
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/2606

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
	q.push(1);
	while (q.size()) {
		int a = q.front();
		visited[a] = true;
		for (unsigned e = 0; e < edge[a].size(); e++) {
			int k = edge[a][e];
			if (!visited[k]) {
				q.push(k);
				visited[k] = true;
			}
		}
		q.pop();
		count++;
	}
	cout << count - 1;


	return 0;
} //
