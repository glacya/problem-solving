// BOJ 28704 - Sum=Product
// 난이도: Platinum IV
// 푼 날짜: 2027-01-01
// https://www.acmicpc.net/problem/28704

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    vector<ll> a(n);
    vector<int> pivots;

    for (int i = 0; i < n; i++) {
        cin >> a[i];

        if (a[i] >= 2) pivots.push_back(i);
    }

    int pk = pivots.size();
    int ans = n;

    for (int i = 0; i < pk; i++) {
        ll product = a[pivots[i]];
        ll sum = a[pivots[i]];

        int left = (i == 0) ? 0 : (pivots[i - 1] + 1);

        // cerr << format("Handling pivots, starting from {}: left bound is {}\n", i, left);

        for (int j = i + 1; j < pk && product <= 300000 * n; j++) {
            int right = (j + 1 == pk) ? n : pivots[j + 1];

            sum += a[pivots[j]];
            product *= a[pivots[j]];

            ll current_sum = right - left - j + i - 1 + sum;

            // cerr << format("\tPivot {}: Right bound is {}, current_sum = {}\n", j, right, current_sum);

            if (current_sum >= product) {
                // cerr << format("\t\tCurrent sum {} >= product {}\n", current_sum, product);
                // cerr << format("\t\tLeft-side space = {}\n", pivots[i] - left);
                // cerr << format("\t\tRight-side space = {}\n", right - pivots[j] - 1);

                int ls = pivots[i] - left;
                int rs = right - pivots[j] - 1;

                if (current_sum - ls - rs > product) {
                    // cerr << format("\t\tSkip: Middle space {} is too large\n", current_sum - ls - rs);
                    continue;
                }
                
                // cerr << format("\t\tMaximum movement allowed by space = {}\n", min(ls, rs));
                // cerr << format("\t\tBlock to drop = {}\n", current_sum - product);

                int drop = current_sum - product;
                int final_cases = drop + 1 - max(0, drop - ls) - max(0, drop - rs);

                // cerr << format("\t\tAdding final {} cases\n", final_cases);

                ans += final_cases;
            }
        }
    }

    cout << ans;
    

    return 0;
}
