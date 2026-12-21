// BOJ 14572 - 스터디 그룹
// 난이도: Platinum V
// 푼 날짜: 2026-12-21
// https://www.acmicpc.net/problem/14572

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, d;
    cin >> n >> k >> d;

    vector<ll> algorithm_count(k);

    vector<pair<int, int>> student(n);

    for (int i = 0; i < n; i++) {
        int m, sd;
        cin >> m >> sd;

        int bits = 0;
        for (int j = 0; j < m; j++) {
            int a;
            cin >> a;

            bits |= (1 << (a - 1));
        }

        student[i] = make_pair(sd, bits);
    }

    sort(student.begin(), student.end());

    // Two pointer: [left, right)
    int left = 0;
    int right = 1;

    int bits_init = student[0].second;
    for (int i = 0; i < k; i++) {
        if (bits_init & (1 << i)) algorithm_count[i]++;
    }

    ll max_efficiency = 0;

    while (true) {
        ll group_size = (ll) (right - left);

        // cerr << format("left = {}, right = {}\n", left, right);

        if (student[right - 1].first - student[left].first > d) {
            int left_bits = student[left].second;
            
            for (int i = 0; i < k; i++) {
                if (left_bits & (1 << i)) algorithm_count[i]--;
            }

            left++;

            continue;
        }

        ll efficiency = group_size;
        ll known_and = 0;
        ll known_or = 0;

        for (int i = 0; i < k; i++) {
            if (algorithm_count[i] == group_size) known_and++;
            if (algorithm_count[i] > 0) known_or++;
        }

        efficiency *= (known_or - known_and);
        max_efficiency = max(efficiency, max_efficiency);

        // Now move to next. Move right, or move left.
        if (right == n) {
            if (left == n - 1) break;

            int left_bits = student[left].second;
            
            for (int i = 0; i < k; i++) {
                if (left_bits & (1 << i)) algorithm_count[i]--;
            }

            left++;
        }
        else {
            int right_bits = student[right].second;
            for (int i = 0; i < k; i++) {
                if (right_bits & (1 << i)) algorithm_count[i]++;
            }

            right++;
        }
    }

    cout << max_efficiency;

    return 0;
}
