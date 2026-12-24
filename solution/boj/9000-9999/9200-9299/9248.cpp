// BOJ 9248 - Suffix Array
// 난이도: Platinum III
// 푼 날짜: 2026-12-24
// https://www.acmicpc.net/problem/9248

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

vector<int> make_lcp(string &s, vector<int> &sa) {
    int n = s.size();

    // pos[sa[i]] = i. It means that suffix s[i:] is at pos[i]-th order on sorted suffix array.
    vector<int> pos(n);
    vector<int> lcp(n);

    for (int i = 0; i < n; i++) {
        pos[sa[i]] = i;
    }
    
    int h = 0;

    for (int i = 0; i < n; i++) {
        int x = pos[i];

        if (x == 0) {
            h = 0;
            continue;
        }

        int j = sa[x - 1];

        while (i + h < n && j + h < n && s[i + h] == s[j + h]) {
            h++;
        }

        lcp[pos[i]] = h;

        if (h > 0) h--;
    }

    return lcp;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    vector<int> sa = make_sa(s);
    vector<int> lcp = make_lcp(s, sa);

    for (int i = 0; i < n; i++) {
        cout << sa[i] + 1 << " ";
    }
    cout << "\n";

    for (int i = 0; i < n; i++) {
        if (i == 0) cout << "x ";
        else cout << lcp[i] << " ";
    }

    return 0;
}
