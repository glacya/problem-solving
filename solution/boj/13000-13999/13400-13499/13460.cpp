// BOJ 13460 - 구슬 탈출 2
// 난이도: Gold I
// 푼 날짜: 2023-05-27
// https://www.acmicpc.net/problem/13460

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>
#include <cassert>

using namespace std;
typedef long long ll;

constexpr int space = 1;
constexpr int wall = 2;
constexpr int hole = 3;

class Node {
public:
    pair<int, int> red;
    pair<int, int> blue;
    int turn = 0;
    string prev;
    
    Node(){}
    Node(pair<int, int> r, pair<int, int> b, int t, string p) {
        this->red = r;
        this->blue = b;
        this->turn = t;
        this->prev = p;
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> board(n, vector<int>(m));
    pair<int, int> red;
    pair<int, int> blue;
    queue<Node> q;
    
    for (int i = 0; i < n; i++) {
        string x;
        cin >> x;
        for (int j = 0; j < m; j++) {
            switch (x[j]) {
                case '#': {
                    board[i][j] = wall;
                    break;
                }
                case 'O': {
                    board[i][j] = hole;
                    break;
                }
                default: {
                    board[i][j] = space;
                    break;
                }
            }
            
            if (x[j] == 'R') red = make_pair(i, j);
            if (x[j] == 'B') blue = make_pair(i, j);
        }
    }
    
    int score = -1;
    q.push(Node(red, blue, 1, ""));
    
    while (!q.empty()) {
        Node node = q.front();
        q.pop();
        
        // cout << node.red.first << " " << node.red.second << ", " << node.blue.first << " " << node.blue.second << ": ";
        // cout << node.turn << ", " << node.prev << "\n";
        
        if (node.turn > 10) {
            score = -1;
            break;
        }
        
        bool completed = false;
        bool failed = false;
        
        if (node.prev != "left") {
            pair<int, int> red_left(node.red);
            pair<int, int> blue_left(node.blue);
            
            while (board[red_left.first][red_left.second] == space) {red_left.first--;}
            if (board[red_left.first][red_left.second] == hole) {
                completed = true;
            }
            red_left.first++;
            
            while (board[blue_left.first][blue_left.second] == space) {blue_left.first--;}
            if (board[blue_left.first][blue_left.second] == hole) {
                failed = true;
            }
            blue_left.first++;
            
            if (red_left == blue_left) {
                if (node.red.first < node.blue.first) {
                    blue_left.first++;
                }
                else {
                    red_left.first++;
                }
            }
            
            if (!failed) {
                if (completed) {
                    score = node.turn;
                    break;
                }
                
                if (node.red != red_left || node.blue != blue_left)
                    q.push(Node(red_left, blue_left, node.turn + 1, "left"));
            }
        }
        
        completed = false;
        failed = false;
        
        if (node.prev != "right") {
            pair<int, int> red_right(node.red);
            pair<int, int> blue_right(node.blue);
            
            while (board[red_right.first][red_right.second] == space) {red_right.first++;}
            if (board[red_right.first][red_right.second] == hole) {
                completed = true;
            }
            red_right.first--;
            
            while (board[blue_right.first][blue_right.second] == space) {blue_right.first++;}
            if (board[blue_right.first][blue_right.second] == hole) {
                failed = true;
            }
            blue_right.first--;
            
            if (red_right == blue_right) {
                if (node.red.first > node.blue.first) {
                    blue_right.first--;
                }
                else {
                    red_right.first--;
                }
            }
            
            if (!failed) {
                if (completed) {
                    score = node.turn;
                    break;
                }
                if (node.red != red_right || node.blue != blue_right)
                    q.push(Node(red_right, blue_right, node.turn + 1, "right"));
            }
        }
        
        completed = false;
        failed = false;
        
        if (node.prev != "up") {
            pair<int, int> red_up(node.red);
            pair<int, int> blue_up(node.blue);
            
            while (board[red_up.first][red_up.second] == space) {red_up.second--;}
            if (board[red_up.first][red_up.second] == hole) {
                completed = true;
            }
            red_up.second++;
            
            while (board[blue_up.first][blue_up.second] == space) {blue_up.second--;}
            if (board[blue_up.first][blue_up.second] == hole) {
                failed = true;
            }
            blue_up.second++;
            
            if (red_up == blue_up) {
                if (node.red.second < node.blue.second) {
                    blue_up.second++;
                }
                else {
                    red_up.second++;
                }
            }
            
            if (!failed) {
                if (completed) {
                    score = node.turn;
                    break;
                }
                
                if (node.red != red_up || node.blue != blue_up)
                    q.push(Node(red_up, blue_up, node.turn + 1, "up"));
            }
        }
        
        completed = false;
        failed = false;
        
        if (node.prev != "down") {
            pair<int, int> red_down(node.red);
            pair<int, int> blue_down(node.blue);
            
            while (board[red_down.first][red_down.second] == space) {red_down.second++;}
            if (board[red_down.first][red_down.second] == hole) {
                completed = true;
            }
            red_down.second--;
            
            while (board[blue_down.first][blue_down.second] == space) {blue_down.second++;}
            if (board[blue_down.first][blue_down.second] == hole) {
                failed = true;
            }   
            blue_down.second--;
            
            if (red_down == blue_down) {
                if (node.red.second > node.blue.second) {
                    blue_down.second--;
                }
                else {
                    red_down.second--;
                }
            }
            
            if (!failed) {
                if (completed) {
                    score = node.turn;
                    break;
                }
                
                if (node.red != red_down || node.blue != blue_down)
                    q.push(Node(red_down, blue_down, node.turn + 1, "down"));
            }
        }
    }
    
    cout << score;
    
    return 0;
}
