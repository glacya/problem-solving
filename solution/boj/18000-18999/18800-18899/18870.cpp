// BOJ 18870 - 좌표 압축
// 난이도: Silver II
// 푼 날짜: 2021-02-24
// https://www.acmicpc.net/problem/18870

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

struct cord {
	int value;
	int index;

	cord(int v, int i) {
		this->value = v;
		this->index = i;
	}
};

bool valcomp(cord a, cord b) {
	return a.value < b.value;
}

int main(void) {
	int n, track = 0;
	cin >> n;
	int* nums = new int[n];
	vector<cord> xs;

	for (int i = 0; i < n; i++) {
		int xi;
		cin >> xi;
		xs.push_back(cord(xi, i));
	}
	sort(xs.begin(), xs.end(), valcomp);

	nums[xs[0].index] = track;
	for (int i = 1; i < n; i++) {
		if (xs[i].value != xs[i - 1].value) track++;
		nums[xs[i].index] = track;
	}

	for (int i = 0; i < n; i++) {
		cout << nums[i] << " ";
	}

	delete[] nums;
	return 0;
} //
