// BOJ 26009 - 험난한 등굣길
// 난이도: Gold II
// 푼 날짜: 2023-10-05
// https://www.acmicpc.net/problem/26009

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> dx = {1, -1, 0, 0};
vector<int> dy = {0, 0, 1, -1};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<bool>> visited(n, vector<bool>(m));
    
    int k;
    cin >> k;
    
    for (int i = 0; i < k; i++) {
        int r, c, d;
        cin >> r >> c >> d;
        r--;
        c--;
        
        for (int x = r - d; x <= r + d; x++) {
            int s = c - d + abs(r - x);
            
            if (x >= 0 && x < n && s >= 0 && s < m)
                visited[x][s] = true;
            
            if (x >= 0 && x < n && (2 * c - s) >= 0 && (2 * c - s) < m)    
                visited[x][2 * c - s] = true;
        }
    }
    
    queue<tuple<int, int, int>> q;
    q.push(make_tuple(0, 0, 0));
    visited[0][0] = true;
    
    int ans = -1;
    
    while (!q.empty() && ans < 0) {
        auto t = q.front();
        q.pop();
        
        int x, y, d;
        tie(x, y, d) = t;
        
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && !visited[nx][ny]) {
                visited[nx][ny] = true;
                
                if (nx == n - 1 && ny == m - 1) {
                    ans = d + 1;
                    break;
                }
                
                q.push(make_tuple(nx, ny, d + 1));
            }
        }
    }
    
    if (ans >= 0) cout << "YES\n" << ans;
    else cout << "NO";
}
