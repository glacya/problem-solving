// BOJ 2448 - 별 찍기 - 11
// 난이도: Gold IV
// 푼 날짜: 2021-06-21
// https://www.acmicpc.net/problem/2448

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
	int N;
	cin >> N;

	vector<string> stars;

	for (int i = 0; (3 << i) <= N; i++) {
		if (i == 0) {
			string s1 = "  *  ";
			string s2 = " * * ";
			string s3 = "*****";
			stars.push_back(s1);
			stars.push_back(s2);
			stars.push_back(s3);
		}
		else {
			int len = (int)stars.size();
			for (int j = 0; j < len; j++) {
				string s = stars[j];
				stars.push_back(s + " " + s);
				stars[j] = string(3 << (i - 1), ' ') + s + string(3 << (i - 1), ' ');
			}
		}
	}

	for (string line : stars) {
		cout << line << "\n";
	}

	return 0;
}
