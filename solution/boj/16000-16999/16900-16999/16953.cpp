// BOJ 16953 - A → B
// 난이도: Silver II
// 푼 날짜: 2021-06-21
// https://www.acmicpc.net/problem/16953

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


int main(void) {
	int A, B, count = 1;
	cin >> A >> B;

	while (B > A) {
		if (B % 10 == 1) {
			B /= 10;
		}
		else if (B % 2 == 0) {
			B /= 2;
		}
		else break;

		count++;
		if (B == A) {
			cout << count;
			return 0;
		}
	}
	cout << -1;

	return 0;
}
