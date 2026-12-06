// BOJ 4200 - Hot Spot
// 난이도: Gold II
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/4200

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> adjx = {-1, 1, 0, 0};
vector<int> adjy = {0, 0, -1, 1};

int bfs(string board) {
    queue<pair<string, int>> q;
    q.push(make_pair(board, 0));
    
    unordered_set<string> status;
    status.insert(board);
    
    while (!q.empty()) {
        string s = q.front().first;
        int d = q.front().second;
        q.pop();
        
        // cout << "=======\nNow with board, dist = " << d << "\n";
        // for (int i = 0; i < 4; i++) {
        //     cout << s.substr(4 * i, 4) << "\n";
        // }
        
        if (s[0] == 'R') return d;
        
        for (int i = 0; i < 16; i++) {
            if (s[i] != '.') {
                int x = i / 4;
                int y = i % 4;
                
                // cout << "Trying to jump robot at " << x << ", " << y << "\n";
                vector<pair<int, int>> swap_candi;
                bool found_rob = false;
                for (int j = x + 1; j < 4; j++) {
                    if (s[j * 4 + y] != '.') {
                        found_rob = true;
                    }
                    else {
                        if (found_rob)
                            swap_candi.push_back({j, y});
                        break;
                    }
                }
            
                found_rob = false;
                for (int j = x - 1; j >= 0; j--) {
                    if (s[j * 4 + y] != '.') {
                        found_rob = true;
                    }
                    else {
                        if (found_rob)
                            swap_candi.push_back({j, y});
                        break;
                    }
                }
                
                found_rob = false;
                for (int j = y - 1; j >= 0; j--) {
                    if (s[x * 4 + j] != '.') {
                        found_rob = true;
                    }
                    else {
                        if (found_rob)
                            swap_candi.push_back({x, j});
                        break;
                    }
                }
                
                found_rob = false;
                for (int j = y + 1; j < 4; j++) {
                    if (s[x * 4 + j] != '.') {
                        found_rob = true;
                    }
                    else {
                        if (found_rob)
                            swap_candi.push_back({x, j});
                        break;
                    }
                }
                
                for (auto p: swap_candi) {
                    int fx = p.first;
                    int fy = p.second;
                    char c1 = s[i];
                    // cout << "  Testing jump to " << fx << ", " << fy << "\n";
                    
                    bool impos = false;
                    for (int j = 0; j < 4; j++) {
                        int nx = fx + adjx[j];
                        int ny = fy + adjy[j];
                        
                        if (nx >= 0 && nx < 4 && ny >= 0 && ny < 4) {
                            char c2 = s[nx * 4 + ny];
                            
                            if (c1 == 'B' && c2 == 'R' || c1 == 'B' && c2 == 'B' || c1 == 'R' && c2 == 'B') {
                                impos = true;
                                break;
                            }
                        }
                    }
                    
                    if (!impos) {
                        // cout << "   Valid test\n";
                        string ns = s;
                        swap(ns[i], ns[fx * 4 + fy]);
                        
                        if (status.find(ns) == status.end()) {
                            status.insert(ns);
                            q.push({ns, d + 1});
                        }
                    }
                    else {
                        // cout << "   Invalid test\n";
                    }
                }
            }
        }
    }
    
    return -1;
}

int main() {
    fastio;
    
    string board;
    
    for (int i = 0; i < 4; i++) {
        string s;
        cin >> s;
        
        board += s;
    }
    
    cout << bfs(board);
}
