// BOJ 17395 - 이진수 변환
// 난이도: Gold V
// 푼 날짜: 2023-07-17
// https://www.acmicpc.net/problem/17395

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    ll x0, N;
    cin >> x0 >> N;
    
    if (N == 1) {
        cout << 0;
        return 0;
    }

    ll ones = 0;
    ll x0c = x0;
    while (x0c) {
        if (x0c % 2) ones++;
        x0c /= 2;
    }
    
    if (ones < N) {
        cout << -1;
        return 0;
    }
    
    ll lower_count = ones - N + 1;
    vector<ll> sequence = {0, 0};
    ll bitmask = 1;
    
    while (ones) {
        if (x0 & bitmask) {
            if (lower_count) {
                sequence[1] += bitmask;
                lower_count--;
            }
            else {
                sequence.push_back(sequence.back() + bitmask);
            }
            
            ones--;
        }
        bitmask <<= 1;
    }
    
    auto it = sequence.rbegin();
    it++;
    for (; it != sequence.rend(); it++) {
        cout << (*it) << " ";
    }
    
    return 0;
}
