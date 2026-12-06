// BOJ 7569 - 토마토
// 난이도: Gold V
// 푼 날짜: 2021-06-20
// https://www.acmicpc.net/problem/7569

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

struct Tomato {
	int x;
	int y;
	int z;

	Tomato(int x, int y, int z) {
		this->x = x;
		this->y = y;
		this->z = z;
	}
};

int main(void) {
	int M, N, H, level = -1;
	cin >> M >> N >> H;
	int immature = 0;
	queue<Tomato> q;

	int*** v = new int** [H];
	bool*** visited = new bool** [H];

	for (int i = 0; i < H; i++) {
		v[i] = new int* [N];
		visited[i] = new bool* [N];
		for (int j = 0; j < N; j++) {
			v[i][j] = new int[M];
			visited[i][j] = new bool[M];
			for (int k = 0; k < M; k++) {
				int x;
				cin >> x;
				visited[i][j][k] = 0;
				if (x == 0) immature++;
				else if (x == 1) {
					q.push(Tomato(i, j, k));
					visited[i][j][k] = 1;
				}
				v[i][j][k] = x;
				
			}
		}
	}
	if (!immature) {
		cout << 0;
		return 0;
	}

	while (!q.empty()) {
		level++;
		//cout << "--Level " << level  << " queue size " << q.size() << endl;
		unsigned qsize = q.size();
		for (unsigned i = 0; i < qsize; i++) {
			Tomato f = q.front();
			//cout << "New entry : " << f.x << " " << f.y << " " << f.z << endl;
			if ((f.x != 0) && (!visited[f.x - 1][f.y][f.z]) && (v[f.x - 1][f.y][f.z] == 0)) {
				visited[f.x - 1][f.y][f.z] = 1;
				immature--;
				q.push(Tomato(f.x - 1, f.y, f.z));
			}
			if ((f.x != H - 1) && (!visited[f.x + 1][f.y][f.z]) && (v[f.x + 1][f.y][f.z] == 0)) {
				visited[f.x + 1][f.y][f.z] = 1;
				immature--;
				q.push(Tomato(f.x + 1, f.y, f.z));
			}
			if ((f.y != 0) && (!visited[f.x][f.y - 1][f.z]) && (v[f.x][f.y - 1][f.z] == 0)) {
				visited[f.x][f.y - 1][f.z] = 1;
				immature--;
				q.push(Tomato(f.x, f.y - 1, f.z));
			}
			if ((f.y != N - 1) && (!visited[f.x][f.y + 1][f.z]) && (v[f.x][f.y + 1][f.z] == 0)) {
				visited[f.x][f.y + 1][f.z] = 1;
				immature--;
				q.push(Tomato(f.x, f.y + 1, f.z));
			}
			if ((f.z != 0) && (!visited[f.x][f.y][f.z - 1]) && (v[f.x][f.y][f.z - 1] == 0)) {
				visited[f.x][f.y][f.z - 1] = 1;
				immature--;
				q.push(Tomato(f.x, f.y, f.z - 1));
			}
			if ((f.z != M - 1) && (!visited[f.x][f.y][f.z + 1]) && (v[f.x][f.y][f.z + 1] == 0)) {
				visited[f.x][f.y][f.z + 1] = 1;
				immature--;
				q.push(Tomato(f.x, f.y, f.z + 1));
			}
			q.pop();
		}
	}
	
	if (immature > 0) cout << -1;
	else cout << level;

	for (int i = 0; i < H; i++) {
		for (int j = 0; j < N; j++) {
			delete[] v[i][j];
			delete[] visited[i][j];
		}
		delete[] v[i];
		delete[] visited[i];
	}
	delete[] v;
	delete[] visited;

	return 0;
}
