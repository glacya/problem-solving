// BOJ 13012 - 접미사 배열 1
// 난이도: Platinum IV
// 푼 날짜: 2026-12-21
// https://www.acmicpc.net/problem/13012

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> make_sa(string &s) {
    int n = s.size();

    // Suffix array.
    // sa[i]: Consider the array of sorted suffix. i-th suffix is equal to s[sa[i]:].
    vector<int> sa(n);
    vector<int> rank(n);
    vector<int> new_rank(n);

    iota(sa.begin(), sa.end(), 0);

    for (int i = 0; i < n; i++) {
        rank[i] = (int) s[i];
    }

    for (int d = 1; d < n; d *= 2) {
        auto cmp = [&](int a, int b) {
            if (rank[a] != rank[b]) return rank[a] < rank[b];

            int ra = (a + d < n) ? rank[a + d] : -1;
            int rb = (b + d < n) ? rank[b + d] : -1;

            return ra < rb;
        };

        sort(sa.begin(), sa.end(), cmp);

        // Starting from rank 0. The goal is to make n - 1 ranks.
        new_rank[sa[0]] = 0;

        for (int i = 1; i < n; i++) {
            new_rank[sa[i]] = new_rank[sa[i - 1]];

            // sa[i - 1] and sa[i] has different rank. increase rank.
            if (cmp(sa[i - 1], sa[i])) {
                new_rank[sa[i]]++;
            }
        }

        rank.swap(new_rank);

        if (rank[n - 1] == n - 1) {
            break;
        }
    }

    return sa;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = (int) s.size();

    vector<int> sa = make_sa(s);

    string array(n, 0);

    // cerr << "Suffix array\n";
    for (int i = 0; i < n; i++) {
        // cerr << sa[i] << " ";
        array[sa[i]] = (char) i;
    }
    // cerr << "\n";

    for (int index = 0; index < n; index++) {
        string base(array);

        while (base[sa[index]] > 0) {
            for (int j = index; j < n; j++) { 
                base[sa[j]]--;
            }

            vector<int> base_sa = make_sa(base);

            // cerr << "\tMid suffix array:\n";
            // for (int k = 0; k < n; k++) {
            //     cerr << base_sa[k] << " ";
            // }
            // cerr << "\n";

            if (base_sa != sa) {
                break;
            }
            else {
                array.swap(base);
            }
        }

        // cerr << format("Loop {} result: {}\n", index, array);
    }

    for (int i = 0; i < n; i++) {
        s[i] -= 'a';
    }

    cout << (s > array ? 1 : 0);

    return 0;
}
