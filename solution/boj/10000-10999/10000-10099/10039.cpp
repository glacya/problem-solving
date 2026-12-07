// BOJ 10039 - 평균 점수
// 난이도: Bronze IV
// 푼 날짜: 2021-02-23
// https://www.acmicpc.net/problem/10039

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main(void){
	int sum = 0;

	for (int i = 0; i < 5; i++) {
		int score;
		cin >> score;
		if (score <= 40) score = 40;
		sum += score / 5;
	}

	cout << sum;

	return 0;
} //
