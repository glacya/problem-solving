// BOJ 17404 - RGB거리 2
// 난이도: Gold IV
// 푼 날짜: 2023-04-22
// https://www.acmicpc.net/problem/17404

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int N;
    cin >> N;

    vector<vector<int>> dists(N, vector<int>(3));
    
    for (int i = 0; i < N; i++) {
        cin >> dists[i][0] >> dists[i][1] >> dists[i][2];
    }
    
    int global_min = 0x7fffffff;
    
    for (int i = 0; i < 3; i++) {
        vector<int> dp(3, 0x3fffffff);
        dp[i] = dists[0][i];
        for (int j = 1; j < N; j++) {
            // p is the next slot
            // cout << "At j = " << j << ", dp is ";
            // for (int x: dp) cout << x << " ";
            // cout << "\n";
            vector<int> nextdp(3, 0x7fffffff);
            for (int p = 0; p < 3; p++) {
                // cout << "Next slot = " << p << "\n";
                // q is the previous slot
                for (int q = 0; q < 3; q++) {
                    // cout << "Checking previous slot " << q << "\n";
                    if (q != p && (j != N - 1 || p != i)) {
                        // cout << "\tok\n";
                        nextdp[p] = min(nextdp[p], dists[j][p] + dp[q]);
                    }
                }
            }
            dp = nextdp;
        }
        
        // cout << *min_element(dp.begin(), dp.end()) << "\n";
        
        global_min = min(*min_element(dp.begin(), dp.end()), global_min);
    }
    
    cout << global_min;
    
    return 0;
}
