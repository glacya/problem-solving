// BOJ 12865 - 평범한 배낭
// 난이도: Gold V
// 푼 날짜: 2021-07-03
// https://www.acmicpc.net/problem/12865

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

struct stuff {
	int weight;
	int value;

	stuff() {
		weight = 0;
		value = 0;
	}
	stuff(int w, int v) {
		this->weight = w;
		this->value = v;
	}
};

struct maxv {
	int index;
	int bagsize;

	maxv() {
		index = 0;
		bagsize = 0;
	}
	maxv(int w, int v) {
		this->index = w;
		this->bagsize = v;
	}
};


int MAX(int a, int b) {
	if (a > b) return a;
	else return b;
}

int max_value(vector<stuff>& info, vector<vector<int>> &answer, int step, int bagsize) {
	//printf("max_value(%d, %d)\n", step, bagsize);
	if ((step == 0) || (bagsize <= 0)) {
		answer[step][bagsize] = 0;
		return 0;
	}
	if ((answer[step - 1][bagsize]) == -1) {
		answer[step - 1][bagsize] = max_value(info, answer, step - 1, bagsize);
	}

	if (info[step].weight > bagsize) {
		answer[step][bagsize] = answer[step - 1][bagsize];
	}
	else {
		if (answer[step - 1][bagsize - info[step].weight] == -1) {
			answer[step - 1][bagsize - info[step].weight] = max_value(info, answer, step - 1, bagsize - info[step].weight);
		}
		answer[step][bagsize] = max(answer[step - 1][bagsize], answer[step - 1][bagsize - info[step].weight] + info[step].value);
	}
	return answer[step][bagsize];
}


int main(void) {
	//cheatkey;

	int N, K;
	cin >> N >> K;
	vector<stuff> info;		// weight, value
	vector<vector<int>> answer(N + 1, vector<int>(K + 1, -1));

	info.push_back(stuff());
	for (int i = 0; i < N; i++) {
		int w, v;
		cin >> w >> v;

		info.push_back(stuff(w, v));
	}

	cout << max_value(info, answer, N, K);

	return 0;
}
