// BOJ 11051 - 이항 계수 2
// 난이도: Silver II
// 푼 날짜: 2023-04-19
// https://www.acmicpc.net/problem/11051

#include <iostream>
#include <algorithm>

using namespace std;
typedef long long ll;

int main() {
    ll N, K;
    ll p = 1e4 + 7;
    
    cin >> N >> K;
    
    K = min(N - K, K);
    
    ll numerator = 1;
    ll denominator = 1;
    
    for (int i = 1; i <= K; i++) {
        numerator = (numerator * (N - K + i)) % p;
        denominator = (denominator * i) % p;
    }
    
    ll reciprocal = 1;
    ll power = p - 2;
    ll frame = denominator;
    while (power > 0) {
        if (power % 2) {
            reciprocal = (reciprocal * frame) % p;
        }
        frame = (frame * frame) % p;
        power /= 2;
    }
    
    cout << (numerator * reciprocal) % p;

    return 0;
}
