// BOJ 2447 - 별 찍기 - 10
// 난이도: Gold V
// 푼 날짜: 2022-03-30
// https://www.acmicpc.net/problem/2447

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

vector<string> star(int level) {
	vector<string> strings;
	if (level == 3) {
		strings.push_back("***");
		strings.push_back("* *");
		strings.push_back("***");
	}
	else {
		vector<string> subarea = star(level / 3);
		
		for (int i = 0; i < level / 3; i++) {
			strings.push_back(subarea[i] + subarea[i] + subarea[i]);
		}
		for (int i = 0; i < level / 3; i++) {
			strings.push_back(subarea[i] + string(level / 3, ' ') + subarea[i]);
		}
		for (int i = 0; i < level / 3; i++) {
			strings.push_back(subarea[i] + subarea[i] + subarea[i]);
		}
	}
	return strings;
}

int main(void) {
	cheatkey;

	int N;
	cin >> N;

	for (auto& x : star(N)) {
		std::cout << x << "\n";
	}
	
}
