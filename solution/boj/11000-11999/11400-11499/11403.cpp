// BOJ 11403 - 경로 찾기
// 난이도: Silver I
// 푼 날짜: 2021-06-19
// https://www.acmicpc.net/problem/11403

#include <iostream>
#include <string>
#include <cstdint>
#include <algorithm>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int N;
	cin >> N;

	bool** dist = new bool* [N];
	for (int i = 0; i < N; i++) {
		dist[i] = new bool[N];
		for (int j = 0; j < N; j++) {
			bool k;
			cin >> k;
			dist[i][j] = k;
		}
	}

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			for (int k = 0; k < N; k++) {
				dist[j][k] = dist[j][k] | (dist[j][i]) & (dist[i][k]);
			}
		}
	}

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			cout << dist[i][j] << " ";
		}
		cout << "\n";
	}

	for (int i = 0; i < N; i++) {
		delete[] dist[i];
	}
	delete[] dist;

	return 0;
}
