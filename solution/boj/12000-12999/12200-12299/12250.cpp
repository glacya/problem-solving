// BOJ 12250 - New Lottery Game (Small)
// 난이도: Bronze III
// 푼 날짜: 2026-03-09
// https://www.acmicpc.net/problem/12250

#include <iostream>
#include <vector>
#include <algorithm>

#define ll long long

using namespace std;

void solve(int case_num)
{
    int a, b, k;
    cin >> a >> b >> k;

    int result = 0;

    for (int i = 0; i < a; i++)
    {
        for (int j = 0; j < b; j++)
        {
            if ((i & j) < k)
            {
                result++;
            }
        }
    }

    cout << "Case #" << case_num << ": " << result << "\n";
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
