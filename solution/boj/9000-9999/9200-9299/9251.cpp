// BOJ 9251 - LCS
// 난이도: Gold IV
// 푼 날짜: 2021-06-21
// https://www.acmicpc.net/problem/9251

#include <iostream>
#include <string>
#include <cstdint>
/*
ios::sync_with_stdio(false);
cin.tie(NULL);
cout.tie(NULL);
*/


using namespace std;

int main(void) {
	string a, b;
	cin >> a >> b;

	int m = a.size() + 1;
	int n = b.size() + 1;
	
	short** lcs = new short * [m];
	for (int i = 0; i < m ; i++) {
		lcs[i] = new short[n];
		lcs[i][0] = 0;
	}
	for (int i = 0; i < n; i++) {
		lcs[0][i] = 0;
	}
	
	for (int i = 1; i < m; i++) {
		for (int j = 1; j < n; j++) {
			if (a[i - 1] == b[j - 1]) {
				lcs[i][j] = lcs[i - 1][j - 1] + 1;
			}
			else {
				short large = lcs[i - 1][j];
				if (large < lcs[i][j - 1]) {
					large = lcs[i][j - 1];
				}
				lcs[i][j] = large;
			}
			//cout << lcs[i][j] << "\t";
		}
		//cout << "\n";
	}

	short ans = lcs[m - 1][n - 1];
	cout << ans << "\n";

	for (int i = 0; i < m; i++) {
		delete[] lcs[i];
	}
	delete[] lcs;

	return 0;
}
