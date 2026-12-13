// BOJ 14500 - 테트로미노
// 난이도: Gold IV
// 푼 날짜: 2021-06-20
// https://www.acmicpc.net/problem/14500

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

struct Point {
	int x;
	int y;
	
	Point() {
		x = 0;
		y = 0;
	}
	Point(int a, int b) {
		x = a;
		y = b;
	}
};

struct Tet {
	Point p[4];
	int xsize;
	int ysize;

	Tet(Point a, Point b, Point c, Point d, int e, int f) {
		p[0] = a;
		p[1] = b;
		p[2] = c;
		p[3] = d;
		ysize = e;
		xsize = f;
	}
};

Tet arr[19] =
{
Tet(Point(0, 0), Point(0, 1), Point(0, 2), Point(1, 1), 3, 2),
Tet(Point(0, 1), Point(1, 0), Point(1, 1), Point(1, 2), 3, 2),
Tet(Point(0, 0), Point(1, 0), Point(1, 1), Point(2, 0), 2, 3),
Tet(Point(0, 1), Point(1, 0), Point(1, 1), Point(2, 1), 2, 3),
Tet(Point(0, 0), Point(0, 1), Point(1, 0), Point(1, 1), 2, 2),

Tet(Point(0, 0), Point(1, 0), Point(1, 1), Point(2, 1), 2, 3),
Tet(Point(0, 1), Point(1, 0), Point(1, 1), Point(2, 0), 2, 3),
Tet(Point(0, 0), Point(0, 1), Point(1, 1), Point(1, 2), 3, 2),
Tet(Point(0, 1), Point(0, 2), Point(1, 0), Point(1, 1), 3, 2),
Tet(Point(0, 0), Point(0, 1), Point(1, 1), Point(2, 1), 2, 3),

Tet(Point(1, 0), Point(1, 1), Point(1, 2), Point(0, 2), 3, 2),
Tet(Point(0, 0), Point(1, 0), Point(2, 0), Point(2, 1), 2, 3), // ㄴ 세로
Tet(Point(0, 0), Point(0, 1), Point(0, 2), Point(1, 0), 3, 2),
Tet(Point(0, 0), Point(0, 1), Point(1, 0), Point(2, 0), 2, 3),
Tet(Point(0, 0), Point(1, 0), Point(1, 1), Point(1, 2), 3, 2),

Tet(Point(0, 1), Point(1, 1), Point(2, 0), Point(2, 1), 2, 3),
Tet(Point(0, 0), Point(0, 1), Point(0, 2), Point(1, 2), 3, 2),
Tet(Point(0, 0), Point(0, 1), Point(0, 2), Point(0, 3), 4, 1),
Tet(Point(0, 0), Point(1, 0), Point(2, 0), Point(3, 0), 1, 4)
};

int sum(Tet& tet, int** board, int x, int y) {
	int s = 0;
	for (int i = 0; i < 4; i++) {
		Point k = tet.p[i];
		s += board[x + k.x][y + k.y];
	}
	return s;
}

int main(void) {
	int N, M, max = 0;
	cin >> N >> M;

	int** board = new int* [N];
	for (int i = 0; i < N; i++) {
		board[i] = new int[M];
		for (int j = 0; j < M; j++) {
			cin >> board[i][j];
		}
	}

	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			for (int k = 0; k < 19; k++) {
				if ((arr[k].xsize + i > N) || (arr[k].ysize + j > M)) continue;
				int value = sum(arr[k], board, i, j);
				if (value > max) {
					max = value;
				}
			}
		}
	}
	cout << max;

	for (int i = 0; i < N; i++) {
		delete[] board[i];
	}
	delete[] board;

	return 0;
}
