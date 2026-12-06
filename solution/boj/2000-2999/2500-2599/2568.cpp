// BOJ 2568 - 전깃줄 - 2
// 난이도: Platinum V
// 푼 날짜: 2023-03-29
// https://www.acmicpc.net/problem/2568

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

bool comp(pair<int, int> a, pair<int, int> b) {
    return a.first < b.first;
}

bool comp2(pair<int, int> a, pair<int, int> b) {
    return a.second < b.second;
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
	int N;
	cin >> N;

	vector<pair<int, int>> list;
	vector<int> position(N);
	vector<pair<int, int>> seq(N);

	for (int i = 0; i < N; i++) {
	    int A, B;
	    cin >> A >> B;
		seq[i] = make_pair(A, B);
	}
	sort(seq.begin(), seq.end(), comp);
	
	for (int i = 0; i < N; i++) {
		auto iter = lower_bound(list.begin(), list.end(), seq[i], comp2);
		if (iter == list.end()) {
			position[i] = distance(list.begin(), list.end());
			list.push_back(seq[i]);
		}
		else {
			*iter = seq[i];
			position[i] = distance(list.begin(), iter);
		}
		
	}
	cout << N - list.size() << endl;

	int size = (int)list.size() - 1;
	int index = N - 1;
	stack<pair<int, int>> result;
	while (size >= 0) {
		if (position[index] == size) {
			result.push(seq[index]);
			size--;
		}
		else index--;
	}
	for (int i = 0; i < N; i++) {
	    if (!result.empty() && result.top().first == seq[i].first) {
	        result.pop();
	    }
	    else {
	        cout << seq[i].first << "\n";
	    }
	}

	return 0;
}
