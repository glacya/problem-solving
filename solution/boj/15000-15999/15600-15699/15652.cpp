// BOJ 15652 - N과 M (4)
// 난이도: Silver III
// 푼 날짜: 2021-06-22
// https://www.acmicpc.net/problem/15652

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <queue>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/


using namespace std;

typedef long long ll;

void printout(vector<int> v, int M, int N) {
	if ((int)v.size() == M) {
		for (auto k : v) {
			cout << k << " ";
		}
		cout << '\n';
		return;
	}
	int x = (v.size() == 0) ? 1 : v.back();
	for (int i = x; i <= N; i++) {
		vector<int> nv = v;
		nv.push_back(i);
		printout(nv, M, N);
	}
}

int main(void) {
	int N, M;
	cin >> N >> M;
	vector<int> v;

	printout(v, M, N);

	return 0;
}
