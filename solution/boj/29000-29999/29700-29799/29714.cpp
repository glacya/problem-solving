// BOJ 29714 - 브실이의 구슬 아이스크림
// 난이도: Silver II
// 푼 날짜: 2025-07-09
// https://www.acmicpc.net/problem/29714

#include <bits/stdc++.h>

#define ll long long
#define fastio ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

using namespace std;

ll mod = 1000000007;


int main() {
    fastio;

    int n;
    cin >> n;

    unordered_map<int, int> beads;

    for (int i = 0; i < n; i++) {
        int bead_type;
        cin >> bead_type;

        beads[bead_type]++;
    }

    int q;
    cin >> q;

    int cnt = n;

    for (int t = 0; t < q; t++) {
        int ai;
        cin >> ai;

        bool all_ok = true;
        unordered_map<int, int> removes;

        for (int i = 0; i < ai; i++) {
            int x;
            cin >> x;

            removes[x]++;
        }

        for (const pair<int, int> &p: removes) {
            if (beads.find(p.first) == beads.end() || beads[p.first] < p.second) {
                all_ok = false;
                break;
            }
        }

        int bi;
        cin >> bi;

        vector<int> adds(bi);

        for (int i = 0; i < bi; i++) {
            cin >> adds[i];
        }

        if (!all_ok) {
            continue;
        }

        cnt += (bi - ai);

        for (const pair<int, int> &p: removes) {
            beads[p.first] -= p.second;
        }

        for (int i = 0; i < bi; i++) {
            beads[adds[i]]++;
        }
    }

    cout << cnt << "\n";

    for (const pair<int, int> &p: beads) {
        for (int i = 0; i < p.second; i++) {
            cout << p.first << " ";
        }
    }
}
