// BOJ 15657 - N과 M (8)
// 난이도: Silver III
// 푼 날짜: 2021-06-22
// https://www.acmicpc.net/problem/15657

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

void printout(vector<int> &v, vector<int> a, int M, int index) {
	if ((int)a.size() == M) {
		for (auto e : a) {
			cout << e << " ";
		}
		cout << "\n";
		return;
	}
	
	for (int i = index; i < (int)v.size(); i++) {
		vector<int> na = a;
		na.push_back(v[i]);
		printout(v, na, M, i);
	}
}

int main(void) {
	int N, M;
	cin >> N >> M;
	vector<int> v;
	vector<int> a;

	for (int i = 0; i < N; i++) {
		int x;
		cin >> x;
		v.push_back(x);
	}
	sort(v.begin(), v.end());

	printout(v, a, M, 0);

	return 0;
}
