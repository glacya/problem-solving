// BOJ 16236 - 아기 상어
// 난이도: Gold III
// 푼 날짜: 2021-03-05
// https://www.acmicpc.net/problem/16236

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int BFS(int start, int sharksize, int ssize, int* space) {
	vector<int> s;
	bool* visited = new bool[ssize * ssize]();
	s.push_back(start);
	visited[start] = 1;
	int distance = 0;

	while (s.size()) {
		unsigned stacksize = s.size();
		sort(s.begin(), s.end());
		for (unsigned i = 0; i < stacksize; i++) {
			int target = s.front();
			if (space[target] < sharksize && space[target]) {
				space[target] = 0;
				space[ssize * ssize] = target;
				return distance;
			}
			int up = target + ssize;
			int down = target - ssize;
			int left = target - 1;
			int right = target + 1;
			s.erase(s.begin());

			if (down >= 0 && space[down] <= sharksize && !visited[down]) {
				s.push_back(down);
				visited[down] = 1;
			}
			if (target % ssize && space[left] <= sharksize && !visited[left]) {
				s.push_back(left);
				visited[left] = 1;
			}
			if (right % ssize && space[right] <= sharksize && !visited[right]) {
				s.push_back(right);
				visited[right] = 1;
			}
			if (up < ssize * ssize && space[up] <= sharksize && !visited[up]) {
				s.push_back(up);
				visited[up] = 1;
			}
		}
		distance++;
	}
	delete[] visited;
	return 0;
}

int main(void) {
	int size;
	cin >> size;
	int* space = new int [size * size + 1];
	int total = 0, second, vertex = 0, fishsize = 2, stack = 0;

	for (int i = 0; i < size * size; i++) {
		cin >> space[i];
		if (space[i] == 9) {
			vertex = i;
			space[i] = 0;
		}
	}

	while (second = BFS(vertex, fishsize, size, space)) {
		total += second;
		stack++;
		vertex = space[size * size];
		if (stack == fishsize) {
			fishsize++;
			stack = 0;
		}
		
	}
	cout << total;

	delete[] space;
	return 0;
}
