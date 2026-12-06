// BOJ 2731 - 1379와 세제곱
// 난이도: Platinum V
// 푼 날짜: 2021-07-08
// https://www.acmicpc.net/problem/2731

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <cmath>
#include <string>
#include <cassert>

#pragma warning(disable : 4996)

#define cheatkey ios::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);

using namespace std;

typedef long long ll;

typedef struct Combination {
	int n1;
	int n2;
	int n3;
	int mult;

	Combination() {
		n1 = 0;
		n2 = 0;
		n3 = 0;
		mult = 0;
	}

	Combination(int n1, int n2, int n3, int mult) {
		this->n1 = n1;
		this->n2 = n2;
		this->n3 = n3;
		this->mult = mult;
	}
} C ;

vector<vector<C>> predata = {
	{C(0, 0, 0, 1)},
	{C(1, 0, 0, 3)},
	{C(2, 0, 0, 3), C(1, 1, 0, 3)},
	{C(3, 0, 0, 3), C(2, 1, 0, 6), C(1, 1, 1, 1)},
	{C(4, 0, 0, 3), C(3, 1, 0, 6), C(2, 2, 0, 3), C(2, 1, 1, 3)},
	{C(5, 0, 0, 3), C(4, 1, 0, 6), C(3, 2, 0, 6), C(3, 1, 1, 3), C(2, 2, 1, 3)},
	{C(6, 0, 0, 3), C(5, 1, 0, 6), C(4, 2, 0, 6), C(3, 3, 0, 3), C(4, 1, 1, 3), C(3, 2, 1, 6), C(2, 2, 2, 1)},
	{C(7, 0, 0, 3), C(6, 1, 0, 6), C(5, 2, 0, 6), C(4, 3, 0, 6), C(5, 1, 1, 3), C(4, 2, 1, 6), C(3, 3, 1, 3), C(3, 2, 2, 3)},
	{C(8, 0, 0, 3), C(7, 1, 0, 6), C(6, 2, 0, 6), C(5, 3, 0, 6), C(4, 4, 0, 3), C(6, 1, 1, 3), C(5, 2, 1, 6), C(4, 3, 1, 6), C(4, 2, 2, 3), C(3, 3, 2, 3)},
	{C(9, 0, 0, 3), C(8, 1, 0, 6), C(7, 2, 0, 6), C(6, 3, 0, 6), C(5, 4, 0, 6), C(7, 1, 1, 3), C(6, 2, 1, 6), C(5, 3, 1, 6), C(4, 4, 1, 3), C(5, 2, 2, 3), C(4, 3, 2, 6), C(3, 3, 3, 1)}
};

int chartoint(char c) {
	return c - '0';
}

char inttochar(int i) {
	return i + '0';
}

int getTimes(int coeff, int digit1) {
	if (digit1 < 0) digit1 += 10;
	//printf("\tgetTimes() : coeff = %d, digit1 = %d\n", coeff, digit1);
	for (int i = 0; i < 10; i++) {
		if ((coeff * i) % 10 == digit1) return i;
	}
	return -1;
}

int MAX(int a, int b) {
	if (a > b) return a;
	else return b;
}


int main(void) {
	//cheatkey;

	int T;
	cin >> T;

	for (int z = 0; z < T; z++) {
		string S;
		cin >> S;

		int ssize = (int)S.size();
		int sum, coeff;

		vector<int> D(ssize);

		switch (S[ssize - 1]) {
		case '9':
			D[0] = 9;
			sum = 72;
			break;
		case '7':
			D[0] = 3;
			sum = 2;
			break;
		case '3':
			D[0] = 7;
			sum = 34;
			break;
		case '1':
			D[0] = 1;
			sum = 0;
			break;
		default:
			D[0] = 0;
			break;
		}
		coeff = 3 * D[0] * D[0];

		for (int i = 1; i < ssize; i++) {
			auto list = predata[i];

			for (auto iter = list.begin(); iter != list.end(); iter++) {
				if (iter == list.begin()) {
					continue;
				}
				else {
					int s = D[iter->n1] * D[iter->n2] * D[iter->n3] * iter->mult;
					sum += s;
					//printf("step %d : added %d\n", i, s);
				}
			}
			//printf("step %d : got %d\n", i, sum);
			D[i] = getTimes(coeff, (chartoint(S[ssize - 1 - i]) - sum)  % 10);
			sum += coeff * D[i];
			sum /= 10;
			//printf("step %d : D[%d] = %d ,sum = %d, moving to next step\n\n", i, i, D[i], sum);
		}

		char* Dchar = new char[ssize + 1];
		Dchar[ssize] = 0;

		for (int i = 0; i < ssize; i++) {
			Dchar[ssize - 1 - i] = inttochar(D[i]);
		}

		int offset = 0;
		while (*(Dchar + offset) == '0') offset++;
		
		cout << Dchar + offset << "\n";

		delete[] Dchar;
	}

	return 0;
}
