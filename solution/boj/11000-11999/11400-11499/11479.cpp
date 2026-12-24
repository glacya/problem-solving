// BOJ 11479 - 서로 다른 부분 문자열의 개수 2
// 난이도: Platinum II
// 푼 날짜: 2026-12-25
// https://www.acmicpc.net/problem/11479

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

vector<int> make_sa_counting_sort(string &s) {
    int n = s.size();
    int m = max(n, 256) + 1;

    vector<int> sa(n);
    vector<int> rank(n + 1);
    vector<int> new_rank(n + 1);
    vector<int> cnt(m);
    vector<int> aux(n);

    iota(sa.begin(), sa.end(), 0);

    for (int i = 0; i < n; i++) {
        rank[i] = (int) s[i];
    }

    for (int d = 1; d < n; d *= 2) {
        fill(cnt.begin(), cnt.end(), 0);

        for (int i = 0; i < n; i++) {
            cnt[rank[min(i + d, n)]]++;
        }

        for (int i = 1; i <= m; i++) {
            cnt[i] += cnt[i - 1];
        }
        
        for (int i = n - 1; i >= 0; i--) {
            int index = --cnt[rank[min(i + d, n)]];
            aux[index] = i;
        }

        fill(cnt.begin(), cnt.end(), 0);

        for (int i = 0; i < n; i++) {
            cnt[rank[i]]++;
        }

        for (int i = 1; i <= m; i++) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            int index = --cnt[rank[aux[i]]];
            sa[index] = aux[i];
        }

        auto cmp = [&](int a, int b) {
            if (rank[a] != rank[b]) return rank[a] < rank[b];

            int ra = (a + d < n) ? rank[a + d] : -1;
            int rb = (b + d < n) ? rank[b + d] : -1;

            return ra < rb;
        };

        // Starting from rank 1. The goal is to make n ranks.
        new_rank[sa[0]] = 1;

        for (int i = 1; i < n; i++) {
            new_rank[sa[i]] = new_rank[sa[i - 1]];

            // sa[i - 1] and sa[i] has different rank. increase rank.
            if (cmp(sa[i - 1], sa[i])) {
                new_rank[sa[i]]++;
            }
        }

        rank.swap(new_rank);

        if (rank[sa[n - 1]] == n) {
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

    vector<int> sa = make_sa_counting_sort(s);

    vector<int> lcp = make_lcp(s, sa);

    ll n = (ll) s.size();
    ll ans = n * (n + 1) / 2;

    for (int v: lcp) {
        ans -= (ll) v;
    }

    cout << ans;

    return 0;
}
