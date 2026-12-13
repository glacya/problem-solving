// BOJ 25942 - Turing’s Challenge
// 난이도: Platinum II
// 푼 날짜: 2026-12-13
// https://www.acmicpc.net/problem/25942

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

struct Data {
    ll index_sum;
    ll index_count;
    ll max_2_index;

    Data(ll is, ll ic, ll m2i): index_sum(is), index_count(ic), max_2_index(m2i) {}
};

Data upside(ll n, ll context) {
    // cerr << format("upside({}, {})\n", n, context);

    if (context == 1) {
        if (n == 0) {
            return Data(1, 1, -1);
        }
        else {
            return Data(3, 2, -1);
        }
    } 
    
    ll subsize = 1LL << (context - 1);

    ll next_n = n - subsize;

    if (next_n < 0) {
        return upside(n, context - 1);
    }

    Data data = upside(next_n, context - 1);
    ll downside_index = -1;

    if (next_n < subsize / 2) {
        downside_index = next_n + subsize / 2 + 1;
    }

    ll new_sum = data.index_sum * 2 + data.index_count * subsize;
    ll new_count = data.index_count * 2;
    ll max_2_index = downside_index;

    if (data.max_2_index >= 0) {
        max_2_index = data.max_2_index + subsize;
    }

    return Data(new_sum, new_count, max_2_index);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        ll x, n;
        cin >> x >> n;
        // cerr << "TEST\n";

        if (x % 4 == 0) {
            cout << "0\n";
            continue;
        }

        if (x % 4 == 2) {
            if (n % 2 == 1) {
                cout << "3\n";
            }
            else {
                cout << "0\n";
            }
            continue;
        }

        ll context = 0;

        while ((1LL << context) <= n) {
            context++;
        }

        Data ans = upside(n, context);

        if (ans.max_2_index == -1) {
            cout << "0\n";
            continue;
        }

        cout << (ans.index_sum + ans.max_2_index) << "\n";
    }

    return 0;
}
