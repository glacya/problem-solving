// BOJ 9020 - 골드바흐의 추측
// 난이도: Silver II
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/9020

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

	int T;
	cin >> T;
	std::vector<int> primes{2};

	for (int i = 3; i <= 9997; i++) {
		if (i == 1) continue;
		bool is_prime = true;
		for (int j = 2; j * j <= i; j++) {
			if (i % j == 0) {
				is_prime = false;
				break;
			}
		}
		if (is_prime) {
			primes.push_back(i);
		}
	}

	for (int q = 0; q < T; q++) {
		int N;
		cin >> N;

		int front = 0;
		int back = primes.size() - 1;
		int x1, x2;

		while (1) {
			if (front > back) {
				break;
			}
			if (primes[front] + primes[back] < N) {
				front++;
			}
			else if (primes[front] + primes[back] > N) {
				back--;
			}
			else {
				x1 = primes[front];
				x2 = primes[back];
				back--;
			}
		}
		cout << x1 << " " << x2 << "\n";
	}
}
