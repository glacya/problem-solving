// BOJ 28079 - 배 옮기기
// 난이도: Platinum V
// 푼 날짜: 2023-09-03
// https://www.acmicpc.net/problem/28079

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

vector<ll> boats;
vector<vector<ll>> dp;

void bfs(int n) {
    queue<pair<int, int>> q;
    q.push(make_pair(0, 0));
    
    int count = 0;
    while (!q.empty()) {
        pair<int, int> p = q.front();
        q.pop();
        count++;
        
        int bitmask = p.first;
        int side = p.second;
        
        // cout << bitset<15>(bitmask) << " " << side << "\n";
        
        if (bitmask == (1 << n) - 1 && side == 1) {
            // cout << "Called total " << count << " times\n";
            return;
        }
        
        if (side == 0) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < i; j++) {
                    if (!(bitmask & (1 << j)) && !(bitmask & (1 << i)) && boats[j] < boats[i]) {
                        int next = bitmask + (1 << j) + (1 << i);
                        
                        if (dp[next][1] < 0) {
                            q.push(make_pair(next, 1));
                            dp[next][1] = boats[i] + dp[bitmask][0];
                        }
                        dp[next][1] = min(boats[i] + dp[bitmask][0], dp[next][1]);
                    } 
                }
            }
        }
        else {
            for (int i = 0; i < n; i++) {
                if (bitmask & (1 << i)) {
                    int next = bitmask & ~(1 << i);
                    
                    if (dp[next][0] < 0) {
                        q.push(make_pair(next, 0));
                        dp[next][0] = boats[i] + dp[bitmask][1];
                    }
                    dp[next][0] = min(boats[i] + dp[bitmask][1], dp[next][0]);
                }
            }
        }
    }
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    boats = vector<ll>(n);
    dp = vector<vector<ll>>(1 << n, vector<ll>(2, -1));
    dp[0][0] = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> boats[i];
    }
    
    if (n == 1) {
        cout << boats[0];
        return 0;
    }
    
    sort(boats.begin(), boats.end());
    
    bfs(n);
    
    cout << dp[(1 << n) - 1][1];
}
