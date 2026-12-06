// BOJ 2638 - 치즈
// 난이도: Gold III
// 푼 날짜: 2023-03-04
// https://www.acmicpc.net/problem/2638

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class Entry {
public:
    int x;
    int y;
    
    Entry(int x, int y) {
        this->x = x;
        this->y = y;
    }
};

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<vector<bool>> cheese;
    vector<vector<bool>> outer_air;
    vector<vector<int>> edges;
    
    int total_cheese = 0;
    int total_time = 0;
    
    for (int i = 0; i < N; i++) {
        cheese.push_back(vector<bool>(M));
        outer_air.push_back(vector<bool>(M, false));
        edges.push_back(vector<int>(M, 0));
        
        for (int j = 0; j < M; j++) {
            int x;
            cin >> x;
            cheese[i][j] = (bool) x;
            
            if (cheese[i][j]) 
                total_cheese++;
        }
    }
    
    queue<Entry> air_queue;
    queue<Entry> cheese_queue;
    
    air_queue.push(Entry(0, 0));
    outer_air[0][0] = true;
    
    while (total_cheese) {
        while (!air_queue.empty()) {
            Entry &entry = air_queue.front();
            int x = entry.x;
            int y = entry.y;
            
            air_queue.pop();
            
            if (x > 0) {
                if (cheese[x - 1][y]) {
                    if (++edges[x - 1][y] >= 2) {
                        cheese_queue.push(Entry(x - 1, y));
                        edges[x - 1][y] = -1000;
                    }
                }
                else if (!outer_air[x - 1][y]) {
                    air_queue.push(Entry(x - 1, y));
                    outer_air[x - 1][y] = true;
                }
            }
            
            if (x < N - 1) {
                if (cheese[x + 1][y]) {
                    if (++edges[x + 1][y] >= 2) {
                        cheese_queue.push(Entry(x + 1, y));
                        edges[x + 1][y] = -1000;
                    }
                }
                else if (!outer_air[x + 1][y]) {
                    air_queue.push(Entry(x + 1, y));
                    outer_air[x + 1][y] = true;
                }
            }
            
            if (y > 0) {
                if (cheese[x][y - 1]) {
                    if (++edges[x][y - 1] >= 2) {
                        cheese_queue.push(Entry(x, y - 1));
                        edges[x][y - 1] = -1000;
                    }
                }
                else if (!outer_air[x][y - 1]) {
                    air_queue.push(Entry(x, y - 1));
                    outer_air[x][y - 1] = true;
                }
            }
            
            if (y < M - 1) {
                if (cheese[x][y + 1]) {
                    if (++edges[x][y + 1] >= 2) {
                        cheese_queue.push(Entry(x, y + 1));
                        edges[x][y + 1] = -1000;
                    }
                }
                else if (!outer_air[x][y + 1]) {
                    air_queue.push(Entry(x, y + 1));
                    outer_air[x][y + 1] = true;
                }
            }
        };
        
        while (!cheese_queue.empty()) {
            Entry &entry = cheese_queue.front();
            int x = entry.x;
            int y = entry.y;
            
            cheese_queue.pop();
            
            cheese[x][y] = false;
            total_cheese--;
            outer_air[x][y] = true;
            air_queue.push(Entry(x, y));
        }
        total_time++;
        
        // cout << "Step " << total_time << endl;
        // for (auto v: cheese) {
        //     for (auto x: v) {
        //         cout << x << " ";
        //     }
        //     cout << endl;
        // }
    }
    
    cout << total_time;
    
    
}
