// BOJ 17144 - 미세먼지 안녕!
// 난이도: Gold IV
// 푼 날짜: 2023-03-04
// https://www.acmicpc.net/problem/17144

#include <iostream>
#include <vector>

using namespace std;

void reset_diff(vector<vector<int>> &diff) {
    for (int i = 0; i < diff.size(); i++) {
        for (int j = 0; j < diff[0].size(); j++) {
            diff[i][j] = 0;
        }
    }
}

int main() {
    int R, C, T;
    cin >> R >> C >> T;

    vector<vector<int>> room;
    vector<vector<int>> diff;
    
    int cleaner_row = 0;
    
    for (int i = 0; i < R; i++) {
        room.push_back(vector<int>(C));
        diff.push_back(vector<int>(C, 0));
        for (int j = 0; j < C; j++) {
            cin >> room[i][j];
            if (room[i][j] == -1 && cleaner_row == 0) {
                cleaner_row = i;
            }
        }
    }
    
    for (int t = 0; t < T; t++) {
        // Diffusion
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (room[i][j] >= 5) {
                    int amount = room[i][j] / 5;
                    int dec_total = 0;
                    
                    if (i + 1 < R && room[i + 1][j] != -1) {
                        diff[i + 1][j] += amount;
                        dec_total += amount;
                    }
                    
                    if (i > 0 && room[i - 1][j] != -1) {
                        diff[i - 1][j] += amount;
                        dec_total += amount;
                    }
                    
                    if (j + 1 < C && room[i][j + 1] != -1) {
                        diff[i][j + 1] += amount;
                        dec_total += amount;
                    }
                    
                    if (j > 0 && room[i][j - 1] != -1) {
                        diff[i][j - 1] += amount;
                        dec_total += amount;
                    }
                    
                    diff[i][j] -= dec_total;
                }
            }
        }
        
        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (room[i][j] != -1) {
                    room[i][j] += diff[i][j];
                }
            }
        }

        int x = cleaner_row - 1;
        int y = 0;
        
        // Ventilation upper loop
        while (x > 0) {
            room[x][y] = room[x - 1][y];
            x--;
        }
        while (y < C - 1) {
            room[x][y] = room[x][y + 1];
            y++;
        }
        while (x < cleaner_row) {
            room[x][y] = room[x + 1][y];
            x++;
        }
        while (y > 0) {
            room[x][y] = room[x][y - 1];
            y--;
        }
        room[cleaner_row][1] = 0; 
        
        // Ventilation lower loop
        x = cleaner_row + 2;
        y = 0;
        
        while (x < R - 1) {
            room[x][y] = room[x + 1][y];
            x++;
        }
        while (y < C - 1) {
            room[x][y] = room[x][y + 1];
            y++;
        }
        while (x > cleaner_row + 1) {
            room[x][y] = room[x - 1][y];
            x--;
        }
        while (y > 0) {
            room[x][y] = room[x][y - 1];
            y--;
        }
        room[cleaner_row + 1][1] = 0;
        
        reset_diff(diff);
    }
    
    int total = 2;
    for (auto x: room) {
        for (int y: x) {
            total += y;
        }
    }
    cout << total;
    
    return 0;
}
