// BOJ 10026 - 적록색약
// 난이도: Gold V
// 푼 날짜: 2021-02-28
// https://www.acmicpc.net/problem/10026

#define _CRT_SECURE_NO_WARNINGS // scanf 사용가능

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

/* 마법의 주문
ios_base::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;
typedef bool (*f)(char, char);

bool equal(char a, char b) {
	return a == b;
}

bool redgreen(char a, char b) {
	if (a == 'R' || a == 'G') {
		return b == 'R' || b == 'G';
	}
	else return a == b;
}

int BFS(int size, f func, char* pixel) {
	queue<int> q;
	bool* visited = new bool[size * size]();
	int index = 0, connected = 0;

	while (index < size * size) {
		if (!visited[index]) {
			char c = pixel[index];
			q.push(index);
			while (q.size()) {
				int v = q.front();
				int up = v + size, down = v - size, left = v - 1, right = v + 1;

				if (up < size * size && !visited[up] && func(c, pixel[up])) {
					visited[up] = 1;
					q.push(up);
				}
				if (down >= 0 && !visited[down] && func(c, pixel[down])) {
					visited[down] = 1;
					q.push(down);
				}
				if (v % size && !visited[left] && func(c, pixel[left])) {
					visited[left] = 1;
					q.push(left);
				}
				if (right % size && !visited[right] && func(c, pixel[right])) {
					visited[right] = 1;
					q.push(right);
				}
				q.pop();
			}
			connected++;
		}
		index++;
	}

	delete[] visited;
	return connected;
}

int main(void) {
	int n;
	cin >> n;
	char* pixel = new char[n * n];

	for (int i = 0; i < n * n; i++) {
		cin >> pixel[i];
	}

	cout << BFS(n, equal ,pixel) << " " << BFS(n, redgreen, pixel);

	delete[] pixel;
	return 0;
}
// 10026
