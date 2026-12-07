// BOJ 11404 - 플로이드
// 난이도: Gold IV
// 푼 날짜: 2021-07-02
// https://www.acmicpc.net/problem/11404

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <cmath>
#include <string>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;


int MIN(int a, int b) {
	if (a < b) return a;
	else return b;
}

int main(void) {
	cheatkey;

	int N, M;
	cin >> N >> M;

	vector<vector<int>> dist(N + 1, vector<int>(N + 1, 0x7fffffff));

	for (int i = 0; i < M; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		if (dist[u][v] > w) dist[u][v] = w;
	}

	for (int i = 1; i <= N; i++) {
		dist[i][i] = 0;
	}

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {
			for (int k = 1; k <= N; k++) {
				if ((dist[i][k] != 0x7fffffff) && (dist[j][i] != 0x7fffffff))
				dist[j][k] = MIN(dist[j][k], dist[j][i] + dist[i][k]);
			}
		}
	}

	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= N; j++) {
			if (dist[i][j] == 0x7fffffff) cout << "0 ";
			else cout << dist[i][j] << " ";
		}
		cout << "\n";
	}

	return 0;
}
