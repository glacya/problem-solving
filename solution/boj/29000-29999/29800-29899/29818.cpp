// BOJ 29818 - 효율적으로 과제하기
// 난이도: Platinum V
// 푼 날짜: 2023-09-16
// https://www.acmicpc.net/problem/29818

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9;

class Node {
public:
    int t;
    int s;
    
    Node() {}
    Node(int t, int s) {
        this->t = t;
        this->s = s;
    }
};

vector<int> cases;

int cx = 0;

void backtrack(int bm, int li, int c, int n, int range) {
    if (c == n) {
        cases[cx++] = bm;
        return;
    }
    
    for (int i = li + 1; i < range; i++) {
        backtrack(bm | (1 << i), i, c + 1, n, range);
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<int> times(n);
    vector<int> scores(n);
    vector<int> deadline(n);
    cases = vector<int>(1 << n);
    
    for (int i = 0; i < n; i++) {
        cin >> times[i] >> deadline[i] >> scores[i];
    }
    
    for (int i = 0; i <= n; i++) {
        backtrack(0, -1, 0, i, n);
    }
    
    vector<Node> dp(1 << n);
    for (int bm: cases) {
        // cout << bitset<20>(bm) << " " << dp[bm].t << " " << dp[bm].s << "\n";
        for (int i = 0; i < n; i++) {
            if (bm & (1 << i)) continue;
            
            int next_bm = bm | (1 << i);
            
            int prev_time = dp[bm].t;
            int prev_score = dp[bm].s;
            
            Node next(times[i] + prev_time, prev_score);
            
            if (next.t <= deadline[i]) {
                next.s += scores[i];
            }
            else if (next.t <= deadline[i] + 24) {
                next.s += scores[i] / 2;
            }
            else {
                next.t -= times[i];
            }
            
            if (dp[next_bm].s < next.s) {
                dp[next_bm] = next;
            }
            else if (dp[next_bm].s == next.s && dp[next_bm].t > next.t) {
                dp[next_bm] = next;
            }
        }
    }
    Node ans = dp[(1 << n) - 1];
    cout << ans.s << " " << ans.t;
}
