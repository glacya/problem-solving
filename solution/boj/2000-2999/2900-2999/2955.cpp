// BOJ 2955 - 스도쿠 풀기
// 난이도: Gold II
// 푼 날짜: 2023-12-25
// https://www.acmicpc.net/problem/2955

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 xll;

int main() {
    fastio;
    
    vector<string> sudoku(9);
    
    for (int i = 0; i < 9; i++) {
        cin >> sudoku[i];
    }
    
    int delta = 1;
    while (delta) {
        delta = 0;
        
        for (int num = 1; num <= 9; num++) {
            char c = (char) (num + '0');
            
            vector<vector<bool>> place(9, vector<bool>(9));
            
            for (int i = 0; i < 9; i++) {
                for (int j = 0; j < 9; j++) {
                    if (sudoku[i][j] == c) {
                        if (place[i][j]) {
                            cout << "ERROR";
                            return 0;
                        }
                        
                        for (int x = 0; x < 9; x++) {
                            place[i][x] = true;
                            place[x][j] = true;
                        }
                        
                        int bx = i - i % 3;
                        int by = j - j % 3;
                        
                        for (int x = bx; x < bx + 3; x++) {
                            for (int y = by; y < by + 3; y++) {
                                place[x][y] = true;
                            }
                        }
                    }
                }
            }
            
            for (int bx = 0; bx < 9; bx += 3) {
                for (int by = 0; by < 9; by += 3) {
                    int box_count = 0;
                    bool has_value = false;
                    int ox = -1;
                    int oy = -1;
                    for (int i = 0; i < 3; i++) {
                        for (int j = 0; j < 3; j++) {
                            if (!place[bx + i][by + j] && sudoku[bx + i][by + j] == '.') {
                                box_count++;
                                ox = bx + i;
                                oy = by + j;
                            }
                            else if (sudoku[bx + i][by + j] == c) has_value = true;
                        }
                    }
                    
                    if (box_count == 1) {
                        sudoku[ox][oy] = c;
                        delta++;
                    }
                    else if (box_count == 0 && !has_value) {
                        cout << "ERROR";
                        return 0;
                    }
                }
            }
        }
    }
    
    for (string s: sudoku) {
        cout << s << "\n";
    }
}
