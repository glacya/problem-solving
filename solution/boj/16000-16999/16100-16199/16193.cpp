// BOJ 16193 - 차이를 최대로 2
// 난이도: Gold II
// 푼 날짜: 2025-02-01
// https://www.acmicpc.net/problem/16193

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

int main() {
    fastio;

    int n;
    cin >> n;

    vector<ll> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    if (n % 2) {
        ll total = 0;

        for (int i = 0; i < n / 2 - 1; i++) {
            total -= 2LL * arr[i];
        }

        ll v1 = -2LL * arr[n / 2 - 1] + arr[n / 2] + arr[n / 2 + 1];
        ll v2 = -arr[n / 2 - 1] - arr[n / 2] + 2LL * arr[n / 2 + 1];

        total += max(v1, v2);
        
        for (int i = n / 2 + 2; i < n; i++) {
            total += 2LL * arr[i];
        }

        cout << total;
    }
    else {
        ll total = arr[n / 2 - 1] - arr[n / 2];

        for (int i = 0; i < n; i++) {
            if (i < n / 2) {
                total -= 2LL * arr[i];
            }
            else {
                total += 2LL * arr[i];
            }
        }

        cout << total;
    }
}
