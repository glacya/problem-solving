// BOJ 13413 - 오셀로 재배치
// 난이도: Silver IV
// 푼 날짜: 2026-03-09
// https://www.acmicpc.net/problem/13413

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

#define ll long long

using namespace std;

void solve(int case_num)
{
    int n;
    string init;
    string goal;

    cin >> n;
    cin >> init >> goal;
    string board(init);

    int equals = 0;
    int diff_blacks = 0;
    int diff_whites = 0;

    for (int i = 0; i < n; i++)
    {
        if (init[i] == goal[i])
        {
            equals++;
        }
        else
        {
            if (init[i] == 'W')
            {
                diff_whites++;
            }
            else
            {
                diff_blacks++;
            }
        }
    }

    int maxv = max(diff_whites, diff_blacks);

    cout << maxv << "\n"; 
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
