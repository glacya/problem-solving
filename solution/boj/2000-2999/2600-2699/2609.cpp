// BOJ 2609 - 최대공약수와 최소공배수
// 난이도: Bronze I
// 푼 날짜: 2021-02-20
// https://www.acmicpc.net/problem/2609

#include <iostream>
#include <vector>

using namespace std;

vector<int> che(void) {
	vector<int> p;
	int c = 5;

	p.push_back(2);
	p.push_back(3);

	while (c <= 10000) {
		bool add = true;
		for (unsigned int i = 0; i < p.size(); i++) {
			if (c % p[i] == 0) {
				add = false;
				break;
			}
			if (c < p[i] * p[i]) break;
		}
		if (add) {
			p.push_back(c);
		}
		c += 2;
	}
	return p;
}

int powof(int base, int power) {
	if (power) return base * powof(base, power - 1);
	else return 1;
}

int main(void) {
	int a, b, min = 1, max = 1;
	cin >> a >> b;
	vector<int> p = che();
	vector<int> pa(p.size()), pb(p.size());

	for (unsigned i = 0; i < p.size(); i++) {
		while (!(a % p[i])) {
			pa[i]++;
			a = a / p[i];
		}
		while (!(b % p[i])) {
			pb[i]++;
			b = b / p[i];
		}
	}
	for (unsigned i = 0; i < p.size(); i++) {
		if (pa[i] < pb[i]) {
			min *= powof(p[i], pa[i]);
			max *= powof(p[i], pb[i]);
		}
		else {
			min *= powof(p[i], pb[i]);
			max *= powof(p[i], pa[i]);
		}
	}
	cout << min << endl << max << endl;
	return 0;
}
