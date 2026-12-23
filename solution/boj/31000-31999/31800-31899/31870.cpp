// BOJ 31870 - 버블버블
// 난이도: Silver III
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/31870

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;


int main() {
    fastio;

    int n;
    cin >> n;

    vector<int> a1(n);
    vector<int> a2;

    int ascend = 0;
    int descend = 0;

    for (int i = 0; i < n; i++) {
        cin >> a1[i];
    }

    a2 = a1;

    for (int i = 0; i < n; i++) {
        for (int j = 1; j < n; j++) {
            if (a1[j - 1] > a1[j]) {
                swap(a1[j - 1], a1[j]);
                ascend++;
            }

            if (a2[j - 1] < a2[j]) {
                swap(a2[j - 1], a2[j]);
                descend++;
            }
        }
    }

    cout << min(ascend, descend + 1) << "\n";
}
