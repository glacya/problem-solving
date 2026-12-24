// BOJ 3847 - Comparing answers
// 난이도: Platinum II
// 푼 날짜: 2026-12-24
// https://www.acmicpc.net/problem/3847

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> mul(vector<vector<int>> &m, vector<int> &v) {
    int n = v.size();
    vector<int> output(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            output[i] += v[j] * m[i][j];
        }
    }

    return output;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 1);

    int k = 10;

    while (true) {
        int n;
        cin >> n;

        if (n == 0) break;

        vector<vector<int>> a(n, vector<int>(n));
        vector<vector<int>> c(n, vector<int>(n));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> a[i][j];
            }
        }

        bool failed = false;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> c[i][j];
            }
        }

        for (int trial = 0; trial < k; trial++) {
            vector<int> rand_vector(n);

            // cerr << format("Trial {}: generating rand vector\n", trial + 1);
            for (int i = 0; i < n; i++) {
                rand_vector[i] = dist(gen);
                // cerr << format("{} ", rand_vector[i]);
            }
            // cerr << "\n";

            vector<int> b = mul(a, rand_vector);
            vector<int> rhs = mul(c, rand_vector);
            vector<int> lhs = mul(a, b);

            for (int i = 0; i < n; i++) {
                if (lhs[i] != rhs[i]) {
                    failed = true;
                    break;
                }
            }
        }

        if (failed) cout << "NO\n";
        else cout << "YES\n";
    }

    return 0;
}
