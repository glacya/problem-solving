// BOJ 14939 - 불 끄기
// 난이도: Platinum IV
// 푼 날짜: 2023-11-09
// https://www.acmicpc.net/problem/14939

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> dx = {-1, 0, 0, 0, 1};
vector<int> dy = {0, -1, 0, 1, 0};

int main() {
    fastio;
    
    vector<string> init_light(10);
    
    for (int i = 0; i < 10; i++) {
        cin >> init_light[i];
    }
    
    int min_light = 101;
    for (int b = 0; b < 1024; b++) {
        vector<string> light(init_light);
        int curr_light = 0;
        
        for (int i = 0; i < 10; i++) {
            if (b & (1 << i)) {
                for (int j = 0; j < 5; j++) {
                    int x = dx[j];
                    int y = i + dy[j];
                    
                    if (x >= 0 && x < 10 && y >= 0 && y < 10) {
                        light[x][y] = '#' + 'O' - light[x][y];
                    }
                }
                
                curr_light++;
            }
        }
        
        for (int i = 1; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (light[i - 1][j] == 'O') {
                    for (int k = 0; k < 5; k++) {
                        int x = i + dx[k];
                        int y = j + dy[k];
                        
                        if (x >= 0 && x < 10 && y >= 0 && y < 10) {
                            light[x][y] = '#' + 'O' - light[x][y];
                        }
                    }
                    
                    curr_light++;
                }
            }
        }
        
        bool failed = false;
        for (int i = 0; i < 10; i++) {
            if (light[9][i] == 'O') {
                failed = true;
                break;
            }
        }
        
        // cout << curr_light << "\n";
        
        if (!failed) min_light = min(min_light, curr_light);
    }
    
    cout << (min_light > 100 ? -1 : min_light);
}
