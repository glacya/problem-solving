// BOJ 13576 - Prefix와 Suffix
// 난이도: Platinum II
// 푼 날짜: 2026-12-21
// https://www.acmicpc.net/problem/13576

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

    int n = (int) s.size();

    vector<int> sa = make_sa(s);
    vector<int> lcp = make_lcp(s, sa);
    vector<int> ans(n);
    vector<int> pos(n);

    stack<int> monotone_stack;
    int max_sa = 0;

    // cerr << format("Suffix Array\n");
    // for (int i = 0; i < n; i++) cerr << sa[i] << " " << s.substr(sa[i]) << "\n";
    // cerr << "\nLCP Array\n";
    // for (int i = 0; i < n; i++) cerr << lcp[i] << " ";
    // cerr << "\n";

    for (int i = 0; i < n; i++) {
        if (sa[i] == 0) max_sa = i;

        pos[sa[i]] = i;

        // cerr << format("Pushed {}\n", s.substr(sa[i]));
        monotone_stack.push(i);

        while (!monotone_stack.empty()) {
            int t = monotone_stack.top();
            int suffix_len = n - sa[t];

            if (i + 1 == n || lcp[i + 1] < suffix_len) {
                monotone_stack.pop();
                ans[suffix_len - 1] = i - t + 1;

                // cerr << format("Popped {} from stack, ans[{}] = {}\n", s.substr(sa[t]), suffix_len - 1, ans[suffix_len - 1]);
            }
            else {
                break;
            }

        }
    }

    // order in suffix array. (sorted)
    vector<int> lcp_from_max_sa(n);
    lcp_from_max_sa[max_sa] = n;

    for (int i = max_sa + 1; i < n; i++) {
        lcp_from_max_sa[i] = min(lcp_from_max_sa[i - 1], lcp[i]);
    }

    for (int i = max_sa - 1; i >= 0; i--) {
        lcp_from_max_sa[i] = min(lcp_from_max_sa[i + 1], lcp[i + 1]);
    }

    int k = 0;

    // cerr << "LCP from max_sa " << max_sa << "\n";
    for (int i = 0; i < n; i++) {
        // cerr << lcp_from_max_sa[i] << " ";
        // cerr << format("Suffix {} at order {}: {}\n", s.substr(sa[i]), i, n - sa[i]);
        if (lcp_from_max_sa[i] == n - sa[i]) {
            k++;
        }
    }
    // cerr << "\n";

    // order: length
    cout << format("{}\n", k);
    for (int i = n - 1; i >= 0; i--) {
        // cerr << lcp_from_max_sa[pos[i]] << " " << s.substr(i) << "\n";

        if (lcp_from_max_sa[pos[i]] != n - i) continue;
        
        cout << format("{} {}\n", n - i, ans[n - i - 1]);
    }

    return 0;
}
