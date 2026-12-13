// BOJ 11725 - 트리의 부모 찾기
// 난이도: Silver II
// 푼 날짜: 2021-06-25
// https://www.acmicpc.net/problem/11725

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <queue>
#include <cstdint>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/
#define DIGIT 1000000000000000ULL


using namespace std;

typedef long long ll;

int main(void) {
	int N;
	cin >> N;

	int* parent = new int[N + 1]();
	vector<vector<int>> edge = vector<vector<int>>(N + 1, vector<int>());
	queue<int> q;

	for (int i = 0; i < N - 1; i++) {
		int u, v;
		cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}
	q.push(1);
	parent[1] = -1;

	while (!q.empty()) {
		int f = q.front();
		for (int x : edge[f]) {
			if (!parent[x]) {
				parent[x] = f;
				q.push(x);
			}
		}
		q.pop();
	}

	for (int i = 2; i <= N; i++) {
		cout << parent[i] << "\n";
	}

	delete[] parent;
	return 0;
}
