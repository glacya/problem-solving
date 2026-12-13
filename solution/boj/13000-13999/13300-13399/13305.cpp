// BOJ 13305 - 주유소
// 난이도: Silver III
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/13305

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

int main(void) {
	cheatkey;

	int N;
	cin >> N;
	N--;
	std::vector<ll> price(N);
	std::vector<ll> distance(N);

	for (int i = 0; i < N; i++) {
		cin >> distance[i];
	}
	for (int i = 0; i < N; i++) {
		cin >> price[i];
	}
	ll fuelprice, total = 0;
	cin >> fuelprice;
	fuelprice = price[0];

	for (int i = 0; i < N; i++) {
		if (fuelprice > price[i]) {
			fuelprice = price[i];
		}
		total += fuelprice * distance[i];
	}
	cout << total;
	
}
