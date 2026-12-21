// BOJ 29703 - 펭귄의 하루
// 난이도: Gold III
// 푼 날짜: 2023-09-09
// https://www.acmicpc.net/problem/29703

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

const vector<int> dx = {1, -1, 0, 0};
const vector<int> dy = {0, 0, 1, -1};

class Node {
public:
    int x;
    int y;
    int k;
    
    Node() {}
    Node(int x, int y, int k) {
        this->x = x;
        this->y = y;
        this->k = k;
    }
};

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<vector<int>>> visited(n, vector<vector<int>>(m, vector<int>(2, -1)));
    vector<string> world(n);
    queue<Node> q;
    
    vector<pair<int, int>> fish(1000);
    int fx = 0;
    for (int i = 0; i < n; i++) {
        cin >> world[i];
        
        size_t spos = world[i].find_first_of('S');
        size_t hpos = world[i].find_first_of('H');
        
        if (spos != string::npos) {
            q.push(Node(i, (int) spos, 0));
            visited[i][(int) spos][0] = 0;
        }
        
        if (hpos != string::npos) {
            q.push(Node(i, (int) hpos, 1));
            visited[i][(int) hpos][1] = 0;
        }
        
        size_t fpos = world[i].find_first_of('F');
        while (fpos != string::npos) {
            fish[fx++] = make_pair(i, (int) fpos);
            fpos = world[i].find_first_of('F', fpos + 1);
        }
    }
    
    // cout << fx << "\n";
    
    while (!q.empty()) {
        Node node = q.front();
        q.pop();
        
        // cout << node.x << " " << node.y << " " << node.k << "\n";
        
        for (int i = 0; i < 4; i++) {
            int nx = node.x + dx[i];
            int ny = node.y + dy[i];
            
            if (nx >= 0 && nx < n && ny >= 0 && ny < m) {
                if (world[nx][ny] != 'D' && visited[nx][ny][node.k] < 0) {
                    visited[nx][ny][node.k] = visited[node.x][node.y][node.k] + 1;
                    q.push(Node(nx, ny, node.k));
                }
                
                // if (world[nx][ny] == 'F' && visited[nx][ny][node.k] >= 0 && visited[nx][ny][1 - node.k] >= 0) {
                //     cout << visited[nx][ny][node.k] + visited[nx][ny][1 - node.k];
                //     return 0;
                // }
            }
        }
    }
    
    int max_count = -1;
    for (int i = 0; i < fx; i++) {
        int x = fish[i].first;
        int y = fish[i].second;
        
        if (visited[x][y][0] >= 0 && visited[x][y][1] >= 0) {
            if (max_count < 0) {
                max_count = visited[x][y][0] + visited[x][y][1];
            }
            else {
                max_count = min(max_count, visited[x][y][0] + visited[x][y][1]);
            }
        }
    }
    
    cout << max_count;
    return 0;
}
