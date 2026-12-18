// BOJ 15319 - 동혁이의 생일선물
// 난이도: Gold IV
// 푼 날짜: 2023-04-17
// https://www.acmicpc.net/problem/15319

#include <iostream>

using namespace std;
typedef long long ll;
constexpr ll p = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    
    ll total = 0;
    for (int i = 0; i < N; i++) {
        ll x, k;
        cin >> x >> k;
        
        ll output = 0;
        ll frame = 1;
        while (k > 0) {
            if (k % 2) {
                output = (output + frame) % p;
            }
            frame = (frame * x) % p;
            k /= 2;
        }
        
        total = (total + output) % p;
    }
    
    cout << total;

    return 0;
}
