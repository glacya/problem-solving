// BOJ 2667 - 단지번호붙이기
// 난이도: Silver I
// 푼 날짜: 2021-06-20
// https://www.acmicpc.net/problem/2667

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
	int N, answer = 0;
	vector<int> t;
	cin >> N;

	char** v = new char* [N];
	bool** visited = new bool* [N];
	cin.get();
	for (int i = 0; i < N; i++) {
		v[i] = new char[N];
		visited[i] = new bool[N];
		for (int j = 0; j < N; j++) {
			v[i][j] = cin.get();
			visited[i][j] = 0;
		}
		cin.get();
	}
	
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if ((!visited[i][j]) && (v[i][j] == '1')) {
				int count = 0;
				queue<pair<int, int>> q;
				answer++;
				visited[i][j] = 1;
				q.push(make_pair(i, j));
				while (!q.empty()) {
					count++;
					int x = q.front().first;
					int y = q.front().second;
					q.pop();
					if ((x != 0) && (!visited[x - 1][y]) && (v[x - 1][y] == '1')) {
						visited[x - 1][y] = 1;
						q.push(make_pair(x - 1, y));
					}
					if ((x != N - 1) && (!visited[x + 1][y]) && (v[x + 1][y] == '1')) {
						visited[x + 1][y] = 1;
						q.push(make_pair(x + 1, y));
					}
					if ((y != 0) && (!visited[x][y - 1]) && (v[x][y - 1] == '1')) {
						visited[x][y - 1] = 1;
						q.push(make_pair(x, y - 1));
					}
					if ((y != N - 1) && (!visited[x][y + 1]) && (v[x][y + 1] == '1')) {
						visited[x][y + 1] = 1;
						q.push(make_pair(x, y + 1));
					}
				}
				t.push_back(count);
			}
		}
	}

	sort(t.begin(), t.end());
	cout << answer << "\n";
	for (auto x : t) {
		cout << x << "\n";
	}

	for (int i = 0; i < N; i++) {
		delete[] v[i];
		delete[] visited[i];
	}
	delete[] v;
	delete[] visited;

	return 0;
}
