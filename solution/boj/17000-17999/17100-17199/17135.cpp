// BOJ 17135 - 캐슬 디펜스
// 난이도: Gold III
// 푼 날짜: 2023-09-27
// https://www.acmicpc.net/problem/17135

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

using namespace std;
typedef long long ll;

int simulate(vector<int> archers, int d, int enemy_count, vector<vector<bool>> enemy) {
    int n = enemy.size();
    int m = enemy[0].size();
    
    int killed_count = 0;
    while (enemy_count > 0) {
        vector<pair<int, int>> marked(3);
        for (int arch = 0; arch < 3; arch++) {
            int min_dist = 100;
            int min_x = 100;
            int min_y = 100;
            
            for (int x = 0; x < n; x++) {
                for (int y = 0; y < m; y++) {
                    int dist = n - x + abs(archers[arch] - y);
                    if (dist > d) continue;
                    
                    if (enemy[x][y]) {
                        if (dist < min_dist) {
                            min_dist = dist;
                            min_x = x;
                            min_y = y;
                        }
                        else if (dist == min_dist && y < min_y) {
                            min_x = x;
                            min_y = y;
                        }
                    }
                }
            }
            
            marked[arch] = make_pair(min_x, min_y);
        }
        
        for (auto p: marked) {
            if (p.first > n) continue;
            
            if (enemy[p.first][p.second]) {
                enemy[p.first][p.second] = false;
                killed_count++;
                enemy_count--;
            }
        }
        
        for (int i = n - 1; i >= 0; i--) {
            for (int j = 0; j < m; j++) {
                if (i == n - 1 && enemy[i][j]) {
                    enemy_count--;
                }
                
                if (i > 0)
                    enemy[i][j] = enemy[i - 1][j];
                else
                    enemy[i][j] = false;
            }
        }
    }
    return killed_count;
}

int main() {
    fastio;
    
    int n, m, d;
    cin >> n >> m >> d;
    
    vector<vector<bool>> enemy(n, vector<bool>(m));
    int enemy_count = 0;
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;
            enemy[i][j] = (x == 1);
            
            if (enemy[i][j]) enemy_count++;
        }
    }
    
    int ans = 0;
    for (int a = 0; a < m; a++) {
        for (int b = a + 1; b < m; b++) {
            for (int c = b + 1; c < m; c++) {
                ans = max(ans, simulate({a, b, c}, d, enemy_count, enemy));
            }
        }
    }
    
    cout << ans;
}
