// BOJ 10692 - Hamzawy
// 난이도: Bronze I
// 푼 날짜: 2026-03-09
// https://www.acmicpc.net/problem/10692

#include <iostream>
#include <vector>
#include <algorithm>

#define ll long long

using namespace std;

vector<ll> weights;

void solve(int case_num)
{
    string s;
    cin >> s;

    int len = (int) s.size();

    for (int i = len / 3; i > 0; i--) {
        string prefix = s.substr(0, i);
        string suffix = s.substr(len - i, i);

        string mid_part = s.substr(i, len - 2 * i);

        // cout << "prefix: " << prefix << "\n";

        
        if (prefix == suffix) {
            size_t pos = mid_part.find(prefix);

            if (pos != string::npos) {
                cout << "Case " << case_num << ": " << prefix << "\n";
                return;
            }
        }

    }

    cout << "Case " << case_num << ": -1\n";
}

int main()
{
    int t;
    cin >> t;

    for (int i = 0; i < t; i++)
    {
        solve(i + 1);
    }
}
