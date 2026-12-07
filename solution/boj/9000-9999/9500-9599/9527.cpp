// BOJ 9527 - 1의 개수 세기
// 난이도: Gold II
// 푼 날짜: 2023-02-27
// https://www.acmicpc.net/problem/9527

#include <vector>
#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <string>

using namespace std;

typedef unsigned long long ull;
typedef long long ll;

ull count_bits(ull n) {
    ull mask = 1ULL << 63;
    ull count = 0;
    while (mask) {
        if (mask & n) count++;
        mask >>= 1;
    }
    return count;
}

ull ones(ull lower, ull upper) {
    // cout << dec << lower << " " << upper << endl;
    if (lower == upper) return count_bits(lower);
    
    ull mask = 1ULL << 63;
    ll split_mask = 1LL << 63;
    int index = 0;
    
    while ((mask & lower) == (mask & upper)) {
        mask >>= 1;
        split_mask >>= 1;
        index++;
    }
    split_mask <<= 1;
    
    // cout << hex << "\tmask = 0x" << mask << ", split_mask = 0x" << split_mask << dec << ", index = " << index << endl;
    
    ull split_value = (lower & split_mask) + mask;
    ull last_ones = ~split_mask;
    
    if ((lower & last_ones) == 0 && ((upper & last_ones) == last_ones)) {
        return (last_ones + 1) * count_bits(lower) + (64 - index) * (1ULL << (63 - index));
    }
    else return ones(lower, split_value - 1) + ones(split_value, upper);
}

int main(void) {
    ull A, B;
    cin >> A >> B;
    
    cout << ones(A, B);
    
    return 0;
}
