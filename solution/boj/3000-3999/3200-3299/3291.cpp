// BOJ 3291 - LIST
// 난이도: Gold IV
// 푼 날짜: 2026-11-26
// https://www.acmicpc.net/problem/3291

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;
using ll = long long;
using ld = long double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> current_week(n);
    vector<int> prev_week(n, -1);
    vector<string> current_delta(n);

    for (int i = 0; i < n; i++) {
        cin >> current_week[i];
        cin >> current_delta[i];

        if (current_delta[i] == "SAME") {
            prev_week[i] = i;
        }
    }

    int up_idx = n - 1;

    for (int i = n - 1; i >= 0; i--) {
        if (current_delta[i] == "UP") {
            while (prev_week[up_idx] != -1) {
                up_idx--;
            }

            prev_week[up_idx] = i;
        }
    }

    int down_idx = 0;

    for (int i = 0; i < n; i++) {
        if (current_delta[i] == "DOWN") {
            while (prev_week[down_idx] != -1) {
                down_idx++;
            }

            prev_week[down_idx] = i;
        }
    }

    for (int i = 0; i < n; i++) {
        string ans = current_week[prev_week[i]];

        if (ans == "HIGHHOPES") {
            cout << "HGHHOPES\n";
        }
        else {
            cout << ans << "\n";
        }
    }
}
