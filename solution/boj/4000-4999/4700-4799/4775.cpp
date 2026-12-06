// BOJ 4775 - Spelling Be
// 난이도: Silver V
// 푼 날짜: 2026-03-09
// https://www.acmicpc.net/problem/4775

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

#define ll long long

using namespace std;

unordered_set<string> words;

void solve(int case_num)
{
    string total_string;

    while (true) {
        string s;
        cin >> s;

        if (s == "-1") {
            break;
        }

        if (words.find(s) == words.end()) {
            total_string += s;
            total_string += '\n';
        }
    }

    if (!total_string.empty()) {
        cout << "Email " << case_num << " is not spelled correctly.\n";
        cout << total_string;
    }
    else {
        cout << "Email " << case_num << " is spelled correctly.\n";
    }
}

int main()
{
    int w;
    cin >> w;

    for (int i = 0; i < w; i++) {
        string s;
        cin >> s;

        words.insert(s);
    }


    int t;
    cin >> t;

    for (int i = 0; i < t; i++)
    {
        solve(i + 1);
    }

    cout << "End of Output\n";
}
