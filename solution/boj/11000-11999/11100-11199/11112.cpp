// BOJ 11112 - Eight puzzle
// 난이도: Gold I
// 푼 날짜: 2023-11-16
// https://www.acmicpc.net/problem/11112

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

int perm(string s) {
    for (int i = 0; i < 9; i++) {
        if (s[i] == '#') {
            s[i] = '0';
            break;
        }
    }
    
    int v = 0;
    int w = 40320;
    vector<bool> app(9);
    
    for (int i = 0; i < 9; i++) {
        int c = (int) (s[i] - '0');
        
        int d = 0;
        for (int j = 0; j < c; j++) {
            if (!app[j]) d++;
        }
        
        app[c] = true;
        
        v += w * d;
        
        if (i < 8)
            w /= (8 - i);
    }
    
    return v;
}

int main() {
    fastio;
    
    vector<int> game(362880, -1);
    queue<pair<string, int>> q;
    
    game[perm("12345678#")] = 0;
    q.push({"12345678#", 0});
    
    while (!q.empty()) {
        string board = q.front().first;
        int d = q.front().second;
        
        q.pop();
        
        int index = board.find_first_of('#');
        int x = index / 3;
        int y = index % 3;
        
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            if (nx >= 0 && nx < 3 && ny >= 0 && ny < 3) {
                int ni = nx * 3 + ny;
                swap(board[index], board[ni]);
                
                int v = perm(board);
                if (game[v] < 0) {
                    game[v] = d + 1;
                    q.push({board, d + 1});
                }
                
                swap(board[index], board[ni]);
            }
        }
    }
    
    int t;
    cin >> t;
    
    while (t--) {
        string s1, s2, s3;
        cin >> s1 >> s2 >> s3;
        
        string s = s1 + s2 + s3;
        int v = game[perm(s)];
        
        if (v < 0) {
            cout << "impossible\n";
        }
        else {
            cout << v << "\n";
        }
    }
}
