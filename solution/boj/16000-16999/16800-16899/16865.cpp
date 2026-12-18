// BOJ 16865 - The Ups and Downs of Investing
// 난이도: Silver V
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/16865

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;

int main() {
    fastio;

    int s, n, m;
    cin >> s >> n >> m;

    vector<int> arr(s);

    for (int i = 0; i < s; i++) {
        cin >> arr[i];
    }

    int ascends = 1;
    int descends = 1;
    bool is_ascending = false;
    bool init = true;

    int peaks = 0;
    int valleys = 0;

    for (int i = 1; i < s; i++) {
        // cout << "Index " << i << "\n";

        if (arr[i] > arr[i - 1]) {
            // Ascend
            if (init) {
                init = false;
            }

            if (is_ascending) {
                // Keep ascending
                ascends++;
            }
            else {
                // Shift! Can be a peak.

                if (ascends >= n && descends >= n) {
                    peaks++;
                    // cout << "Peak found\n";
                }

                ascends = 2;
            }
        }
        else {
            // Descend
            if (init) {
                init = false;
                is_ascending = true;
            }

            if (is_ascending) {
                // Shift! Can be a valley.

                if (ascends >= m && descends >= m) {
                    valleys++;
                    // cout << "Valley found\n";
                }

                descends = 2;
            }
            else {
                // Keep descending
                descends++;
            }
        }

        is_ascending = arr[i] > arr[i - 1];
    }

    if (is_ascending) {
        if (ascends >= m && descends >= m) {
            valleys++;
        }
    }
    else {
        if (ascends >= n && descends >= n) {
            peaks++;
        }
    }


    cout << peaks << " " << valleys << "\n";
}
