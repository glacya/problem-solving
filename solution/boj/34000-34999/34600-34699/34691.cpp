// BOJ 34691 - 대전과학고등학교를 사랑하십니까?
// 난이도: Bronze V
// 푼 날짜: 2026-12-11
// https://www.acmicpc.net/problem/34691

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using ld = long double;
using xll = __int128;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        string s;
        cin >> s;

        if (s == "animal") {
            cout << "Panthera tigris\n";
        }
        else if (s == "tree") {
            cout << "Pinus densiflora\n";
        }
        else if (s == "flower") {
            cout << "Forsythia koreana\n";
        }
        else {
            break;
        }
    }
    

    return 0;
}
