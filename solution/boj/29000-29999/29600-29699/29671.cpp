// BOJ 29671 - Игра <<Делимость>>
// 난이도: Gold III
// 푼 날짜: 2026-11-27
// https://www.acmicpc.net/problem/29671

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <map>
#include <cstring>
#include <cmath>

using namespace std;
using ll = long long;
using ld = long double;

constexpr int UNKNOWN = 0;
constexpr int LOSE = 1;
constexpr int DRAW = 2;
constexpr int WIN = 3;

int dp[51][51][51][3][3];

int result(int my, int opponent) {
    if (my == 0 && opponent == 0) {
        return DRAW;
    }
    else if (my != 0 && opponent != 0) {
        return DRAW;
    }
    else if (my == 0 && opponent != 0) {
        return WIN;
    }
    else {
        return LOSE;
    }
}

int solve(int c0, int c1, int c2, int my, int opponent) {
    if (dp[c0][c1][c2][my][opponent] != UNKNOWN) {
        // Cached.
        return dp[c0][c1][c2][my][opponent];
    }
    
    if (c0 + c1 + c2 == 0) {
        // Terminal point.
        int game_result = result(my, opponent);
        return game_result;
    }

    // cout << "solve(" << c0 << ", " << c1 << ", " << c2 << ", " << my << ", " << opponent << ")\n";

    // The player can choose one of the cards available.
    // The most optimal move is to choose opponent-losing case.
    int optimal_result = WIN;

    if (c0 > 0) {
        int c0_result = solve(c0 - 1, c1, c2, opponent, my);
        optimal_result = min(optimal_result, c0_result);
    }

    if (c1 > 0) {
        int c1_result = solve(c0, c1 - 1, c2, opponent, (my + 1) % 3);
        optimal_result = min(optimal_result, c1_result);
    }

    if (c2 > 0) {
        int c2_result = solve(c0, c1, c2 - 1, opponent, (my + 2) % 3);
        optimal_result = min(optimal_result, c2_result);
    }

    dp[c0][c1][c2][my][opponent] = 4 - optimal_result;

    // cout << "\tResult of solve(" << c0 << ", " << c1 << ", " << c2 << ", " << my << ", " << opponent << ") = " << 4 - optimal_result << "\n";

    return 4 - optimal_result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    memset(dp, UNKNOWN, sizeof(dp));

    vector<int> cards(3);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cards[(x + 30000) % 3]++;
    }

    int final_result = solve(cards[0], cards[1], cards[2], 0, 0);

    if (final_result == LOSE) {
        cout << "SECOND";
    }
    else if (final_result == DRAW) {
        cout << "DRAW";
    }
    else {
        cout << "FIRST";
    }
}
