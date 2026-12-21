// BOJ 17070 - 파이프 옮기기 1
// 난이도: Gold V
// 푼 날짜: 2023-03-04
// https://www.acmicpc.net/problem/17070

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

constexpr int HORIZONTAL = 1;
constexpr int VERTICAL = 2;
constexpr int DIAGONAL = 3;

class Entry {
    public:
    int x;
    int y;
    int direction;
    
    Entry(int x, int y, int direction) {
        this->x = x;
        this->y = y;
        this->direction = direction;
    }
};

int main() {
    int N;
    cin >> N;

    vector<vector<bool>> wall(N);
    
    for (int i = 0; i < N; i++) {
        wall[i] = vector<bool>(N);
        for (int j = 0; j < N; j++) {
            bool x;
            cin >> x;
            wall[i][j] = (bool) x;
        }
    }
    
    queue<Entry> entry_queue;
    int result = 0;
    
    entry_queue.push(Entry(0, 1, HORIZONTAL));
    
    while (!entry_queue.empty()) {
        Entry &current = entry_queue.front();
        int x = current.x;
        int y = current.y;
        int direction = current.direction;
        
        if ((x == N - 1) && (y == N - 1)) {
            entry_queue.pop();
            result++;
            continue;
        }
        
        switch (direction) {
            case HORIZONTAL: {
                if (y + 1 < N) {
                    if (!wall[x][y + 1]) {
                        entry_queue.push(Entry(x, y + 1, HORIZONTAL));
                    }
                    
                    if (!(x + 1 >= N || wall[x][y + 1] || wall[x + 1][y] || wall[x + 1][y + 1])) {
                        entry_queue.push(Entry(x + 1, y + 1, DIAGONAL));
                    }
                }
                break;
            }
            case VERTICAL: {
                if (x + 1 < N) {
                    if (!wall[x + 1][y]) {
                        entry_queue.push(Entry(x + 1, y, VERTICAL));
                    }
                    
                    if (!(y + 1 >= N || wall[x + 1][y] || wall[x][y + 1] || wall[x + 1][y + 1])) {
                        entry_queue.push(Entry(x + 1, y + 1, DIAGONAL));
                    }
                }
                break;
            }
            case DIAGONAL: {
                if (!(x + 1 >= N || wall[x + 1][y])) {
                    entry_queue.push(Entry(x + 1, y, VERTICAL));
                }
                
                if (!(y + 1 >= N || wall[x][y + 1])) {
                    entry_queue.push(Entry(x, y + 1, HORIZONTAL));
                }
                
                if (!(x + 1 >= N || y + 1 >= N || wall[x + 1][y] || wall[x][y + 1] || wall[x + 1][y + 1])) {
                        entry_queue.push(Entry(x + 1, y + 1, DIAGONAL));
                }
                break;
            }
            default:
                exit(0);
        }
        
        entry_queue.pop();
    }
    
    cout << result;
    
    return 0;
}
