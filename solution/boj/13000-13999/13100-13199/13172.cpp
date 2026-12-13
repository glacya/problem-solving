// BOJ 13172 - Σ
// 난이도: Gold IV
// 푼 날짜: 2023-03-29
// https://www.acmicpc.net/problem/13172

#include <iostream>

using namespace std;

typedef long long ll;

constexpr ll M = 1e9 + 7;

ll integerize(ll a, ll b) {
    ll power = M - 2;
    ll result = a;
    ll frame = b;
    while (power > 0) {
        if (power % 2) {
            result = (result * frame) % M;
        }
        frame = (frame * frame) % M;
        power >>= 1;
    }
    return result;
}

int main(void) {
	int N;
	cin >> N;
    
	ll expectation_sum = 0;
	for (int i = 0; i < N; i++) {
	    ll ni, si;
	    cin >> ni >> si;
	    
	    expectation_sum = (expectation_sum + integerize(si, ni)) % M;
	}
	cout << expectation_sum;

	return 0;
}
