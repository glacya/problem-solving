// BOJ 8972 - 미친 아두이노
// 난이도: Gold III
// 푼 날짜: 2023-10-08
// https://www.acmicpc.net/problem/8972

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> dy = {-1, 0, 1, -1, 0, 1, -1, 0, 1};
vector<int> dx = {1, 1, 1, 0, 0, 0, -1, -1, -1};

int main() {
    fastio;
    
    int r, c;
    cin >> r >> c;
    
    vector<string> board(r);
    pair<int, int> you;
    set<pair<int, int>> death;
    set<pair<int, int>> ard;
    
    for (int i = 0; i < r; i++) {
        string s;
        cin >> s;
        
        board[i] = s;
        
        for (int j = 0; j < c; j++) {
            if (s[j] == 'R') {
                ard.insert(make_pair(i, j));
                board[i][j] = '.';
            }
            else if (s[j] == 'I') {
                you = make_pair(i, j);
                board[i][j] = '.';
            }
        }
    }
    
    string move;
    cin >> move;
    
    for (int i = 0; i < move.size(); i++) {
        // Step 1: You move.
        you.first += dx[move[i] - '1'];
        you.second += dy[move[i] - '1'];
        
        // cout << "Your location: " << you.first << ", " << you.second << "\n";
        
        // Step 2: Find if you crashed
        if (ard.find(you) != ard.end()) {
            cout << "kraj " << i + 1;
            return 0;
        }
        
        // Step 3: Update enemy arduino location
        set<pair<int, int>> next_ard;
        
        for (auto p: ard) {
            pair<int, int> np = p;
            
            if (np.first < you.first) np.first++;
            else if (np.first > you.first) np.first--;
            
            if (np.second < you.second) np.second++;
            else if (np.second > you.second) np.second--;
            
            // cout << "Enemy location: " << np.first << ", " << np.second << "\n";
            
            if (next_ard.find(np) != next_ard.end()) {
                death.insert(np);
            }
            else next_ard.insert(np);
        }
        
        // Step 4: Check if you crashed, again
        if (next_ard.find(you) != next_ard.end()) {
            cout << "kraj " << i + 1;
            return 0;
        }
        
        // Step 5: Blow up overlapped enemy arduinos
        for (auto p: death) {
            next_ard.erase(p);
        }
        death = set<pair<int, int>>();
        
        ard = next_ard;
    }
    
    for (auto p: ard) {
        board[p.first][p.second] = 'R';
    }
    board[you.first][you.second] = 'I';
    
    for (string s: board) {
        cout << s << "\n";
    }
    
    return 0;
}
