// BOJ 14003 - 가장 긴 증가하는 부분 수열 5
// 난이도: Platinum V
// 푼 날짜: 2021-06-27
// https://www.acmicpc.net/problem/14003

#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <cstdint>

#pragma warning(disable : 4996)
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/

using namespace std;

typedef long long ll;

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
	int N;
	cin >> N;

	vector<int> list;
	vector<int> position(N);
	vector<int> seq(N);

	for (int i = 0; i < N; i++) {
		cin >> seq[i];
	}
	
	for (int i = 0; i < N; i++) {
		auto iter = lower_bound(list.begin(), list.end(), seq[i]);
		if (iter == list.end()) {
			position[i] = distance(list.begin(), list.end());
			list.push_back(seq[i]);
		}
		else {
			*iter = seq[i];
			position[i] = distance(list.begin(), iter);
		}
		
	}
	cout << list.size() << endl;

	int size = (int)list.size() - 1;
	int index = N - 1;
	stack<int> result;
	while (size >= 0) {
		if (position[index] == size) {
			result.push(seq[index]);
			size--;
		}
		else index--;
	}
	while (result.size()) {
		cout << result.top() << " ";
		result.pop();
	}

	return 0;
}
