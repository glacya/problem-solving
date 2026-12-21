// BOJ 25501 - 재귀의 귀재
// 난이도: Bronze II
// 푼 날짜: 2026-12-07
// https://www.acmicpc.net/problem/25501

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

ld pi = 3.14159253;

bool rec(const string &s, int l, int r, int &value) {
    value++;
    if(l >= r) return 1;
    else if (s[l] != s[r]) return 0;
    else return rec(s, l + 1, r - 1, value);
}

int main() {    
    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        int value = 0;
        int result = rec(s, 0, (int) s.size() - 1, value);

        cout << result << " " << value << "\n";
    }

    return 0;
}
