// BOJ 9375 - 패션왕 신해빈
// 난이도: Silver III
// 푼 날짜: 2021-03-05
// https://www.acmicpc.net/problem/9375

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

int main(void) {
	int n;
	cin >> n;

	for (int i = 0; i < n; i++) {
		int wearnum, total = 1;
		vector<pair<string, int>> closet;
		cin >> wearnum;
		for (int j = 0; j < wearnum; j++) {
			string w, wtype;
			bool inside = true;
			cin >> w >> wtype;
			for (unsigned k = 0; k < closet.size(); k++) {
				if (closet[k].first == wtype) {
					closet[k].second++;
					inside = false;
					break;
				}
			}
			if (inside) {
				closet.push_back(pair<string, int>(wtype, 2));
			}
		}
		for (pair<string, int> a : closet) {
			total *= a.second;
		}
		cout << total - 1 << "\n";
	}

	return 0;
}
