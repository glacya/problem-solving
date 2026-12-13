// BOJ 11651 - 좌표 정렬하기 2
// 난이도: Silver V
// 푼 날짜: 2022-02-19
// https://www.acmicpc.net/problem/11651

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <string>
#include <cassert>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

bool comp(pair<int, int> a, pair<int, int> b) {
	if (a.second == b.second) {
		return a.first < b.first;
	}
	return a.second < b.second;
}

int main(void) {
	cheatkey;

	int N;
	cin >> N;

	pair<int, int>* arr = new pair<int, int>[N];

	for (int i = 0; i < N; i++) {
		int x, y;
		cin >> x >> y;

		arr[i] = make_pair(x, y);
	}

	sort(arr, arr + N, comp);

	for (int i = 0; i < N; i++) {
		cout << arr[i].first << " " << arr[i].second << "\n";
	}
	
}
