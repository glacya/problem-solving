// BOJ 2957 - 이진 탐색 트리
// 난이도: Platinum V
// 푼 날짜: 2021-06-28
// https://www.acmicpc.net/problem/2957

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);

	map<int, int> M;
	int N;
	long long sum = 0;
	cin >> N;
	for (int i = 0; i < N; i++) {
		int k;
		cin >> k;
		if (!i) {
			M[k] = 0;
		}
		else {
			auto iter = M.lower_bound(k);
			auto iter2 = iter;
			if (iter != M.begin()) iter--;
			if (iter2 == M.end()) iter2--;
			int val = (iter->second < iter2->second) ? iter2->second : iter->second;
			M[k] = val + 1;
			sum += (long long) val + 1;

		}
		cout << sum << "\n";
	}


	return 0;
}
