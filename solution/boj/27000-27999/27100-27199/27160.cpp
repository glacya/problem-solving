// BOJ 27160 - 할리갈리
// 난이도: Bronze II
// 푼 날짜: 2026-12-07
// https://www.acmicpc.net/problem/27160

#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <queue>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <cstring>
#include <tuple>
#include <cmath>
#include <type_traits>

using namespace std;
using ll = long long;
using ld = long double;

int main() {    
    int n;
    cin >> n;

    unordered_map<string, int> fruits;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        int x;
        cin >> x;

        if (fruits.find(s) == fruits.end())
            fruits[s] = 0;

        fruits[s] += x;
    }

    for (auto &p: fruits) {
        if (p.second == 5) {
            cout << "YES\n";
            return 0;
        }
    }

    cout << "NO\n";

    return 0;
}
