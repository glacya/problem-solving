// BOJ 14399 - 2연산
// 난이도: Platinum IV
// 푼 날짜: 2026-12-12
// https://www.acmicpc.net/problem/14399

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int min_length = 1e9;
    unordered_set<int> is;

    for (int i = 1; i < n; i++) {
        int a = i;
        int b = n - i;

        int this_length = 0;

        while (a > 0 && b > 0) {
            if (a >= b) {
                this_length += a / b;

                a = a % b;
            }
            else {
                this_length += b / a;

                b = b % a;
            }
        }

        // cerr << format("Reduced ({}, {}) to ({}, {})\n", i, n - i, a, b);

        // Impossible case.
        if (a + b != 1) continue;

        if (this_length < min_length) {
            is.clear();
            min_length = this_length;
            is.insert(i);
        }
        else if (this_length == min_length) {
            is.insert(i);
        }
    }

    // cerr << "Survived index\n";
    // for (int i: is) {
    //     cerr << i << " ";
    // }
    // cerr << "\n";

    set<string> ans;

    for (int index: is) {
        int a = index;
        int b = n - index;
        string built_str;

        // cerr << "Building string for index " << index << "\n";

        while (a > 0 && b > 0) {
            if (a >= b) {
                built_str = string(a / b, 'X') + built_str;
                a = a % b;
            }
            else {
                built_str = string(b / a, 'Y') + built_str;
                b = b % a;
            }
            // cerr << format("({}, {}):  built_str = {}\n", a, b, built_str);
        }

        ans.insert(built_str.substr(1, string::npos));
    }

    cout << *ans.begin() << 'X';

    return 0;
}
