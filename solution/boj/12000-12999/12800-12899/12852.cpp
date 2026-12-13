// BOJ 12852 - 1로 만들기 2
// 난이도: Gold V
// 푼 날짜: 2021-06-20
// https://www.acmicpc.net/problem/12852

#include <iostream>
#include <string>
#include <queue>
#include <stack>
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
	int N, distance = 0;
	cin >> N;
	int* trace = new int[N + 1]();
	queue<int> q;
	stack<int> s;

	q.push(N);
	trace[N] = N + 1;

	while (!q.empty()) {
		unsigned qsize = q.size();
		distance++;
		for (unsigned i = 0; i < qsize; i++) {
			int f = q.front();
			q.pop();
			if (f == 1) {
				goto Out;
			}
			if ((f % 3 == 0) && (trace[f / 3] == 0)) {
				trace[f / 3] = f;
				q.push(f / 3);
			}
			if ((f % 2 == 0) && (trace[f / 2] == 0)) {
				trace[f / 2] = f;
				q.push(f / 2);
			}
			if (trace[f - 1] == 0) {
				trace[f - 1] = f;
				q.push(f - 1);
			}
		}
	}

Out:
	cout << distance - 1 << endl;
	s.push(1);
	for (int prev = trace[1]; prev <= N; prev = trace[prev]) {
		s.push(prev);
	}

	while (!s.empty()) {
		cout << s.top() << " ";
		s.pop();
	}

	delete[] trace;
	return 0;
}
