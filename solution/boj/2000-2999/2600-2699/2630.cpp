// BOJ 2630 - 색종이 만들기
// 난이도: Silver II
// 푼 날짜: 2021-02-25
// https://www.acmicpc.net/problem/2630

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <utility>
#include <queue>
#include <algorithm>

using namespace std;
int save[2] = { 0, 0 }; // 0인 구역, 1인 구역의 수

struct score {
	int white;
	int blue;

	score() {

	}
	score(int w, int b) {
		this->white = w;
		this->blue = b;
	}

	int size(void) {
		return this->white + this->blue;
	}
};

score color(int row, int col, int size, bool** paper) {
	if (size == 1) {
		int a = paper[row][col];
		if (a) return score(0, 1);
		else return score(1, 0);
	}
	else {
		score c[4];
		c[0] = color(row, col, size / 2, paper);
		c[1] = color(row + size / 2, col, size / 2, paper);
		c[2] = color(row, col + size / 2, size / 2, paper);
		c[3] = color(row + size / 2, col + size / 2, size / 2, paper);
		for (int i = 1; i < 4; i++) {
			if (c[i].white != c[0].white || c[i].blue != c[0].blue)
				return score(c[0].white + c[1].white + c[2].white + c[3].white, c[0].blue + c[1].blue + c[2].blue + c[3].blue);
		}
		if (c[0].size() == 1) return c[0];
		else return score(c[0].white + c[1].white + c[2].white + c[3].white, c[0].blue + c[1].blue + c[2].blue + c[3].blue);
	}
}


int main(void) {
	int n;
	cin >> n;

	bool** paper = new bool*[n];
	for (int i = 0; i < n; i++) {
		paper[i] = new bool[n]();
	}

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			int a;
			cin >> a;
			paper[i][j] = (bool)a;
		}
	}
	
	score result = color(0, 0, n, paper);
	cout << result.white << endl << result.blue;

	for (int i = 0; i < n; i++) {
		delete[] paper[i];
	}
	delete[] paper;
	return 0;
} // 2630
