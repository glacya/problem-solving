// BOJ 11653 - 소인수분해
// 난이도: Bronze I
// 푼 날짜: 2022-02-15
// https://www.acmicpc.net/problem/11653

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

	std::vector<int> primes{ 2, 3 };

	int div = 5;
	while (div * div < 10000000) {
		bool is_prime = true;
		for (int p : primes) {
			if (div % p == 0) {
				is_prime = false;
				break;
			}
		}

		if (is_prime) {
			primes.push_back(div);
		}

		div += 2;
	}

	int N, i = 0;
	cin >> N;

	while (i < primes.size()) {
		if (N % primes[i] == 0) {
			N = N / primes[i];
			cout << primes[i] << "\n";
		}
		else i++;
	}
	if (N > 1) {
		cout << N;
	}
}
