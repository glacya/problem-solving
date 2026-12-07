// BOJ 7662 - 이중 우선순위 큐
// 난이도: Gold IV
// 푼 날짜: 2021-02-26
// https://www.acmicpc.net/problem/7662

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

int main(void) {
	int n;
	cin >> n;

	for (int a = 0; a < n; a++) {
		multiset<int> s;
		int k;
		cin >> k;
		for (int i = 0; i < k; i++) {
			char op;
			int key;
			cin >> op >> key;

			if (op == 'I') {
				s.insert(key);
			}
			else {
				if (s.size()) {
					if (key > 0) {
						auto iter = s.end();
						iter--;
						s.erase(iter);
					}
					else {
						s.erase(s.begin());
					}
				}
				else continue;
			}
		}
		if (s.size()) {
			cout << *(s.rbegin()) << " " << *(s.begin()) << endl;
		}
		else {
			cout << "EMPTY" << endl;
		}
	}

} // 7662
