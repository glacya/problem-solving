// BOJ 21736 - 헌내기는 친구가 필요해
// 난이도: Silver II
// 푼 날짜: 2023-06-06
// https://www.acmicpc.net/problem/21736

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <queue>

using namespace std;

class Node {
    public:
    int x = 0;
    int y = 0;
    
    Node(){}
    Node(int x, int y) {
        this->x = x;
        this->y = y;
    }
};

int main(void) {
    int n, m;
    cin >> n >> m;
    vector<string> campus(n);
    Node start;
    
    for (int i = 0; i < n; i++) {
        cin >> campus[i];
        
        for (int j = 0; j < m; j++) {
            if (campus[i][j] == 'I') {
                start = Node(i, j);
            }
        }
    }
    
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<Node> q;
    q.push(start);
    
    int score = 0;
    while (!q.empty()) {
        Node node = q.front();
        q.pop();
        
        if (visited[node.x][node.y]) continue;
        
        if (campus[node.x][node.y] == 'P') score++;
        visited[node.x][node.y] = true;
        
        if (node.x > 0 && campus[node.x - 1][node.y] != 'X') {
            q.push(Node(node.x - 1, node.y));
        }
        
        if (node.x < n - 1 && campus[node.x + 1][node.y] != 'X') {
            q.push(Node(node.x + 1, node.y));
        }
        
        if (node.y > 0 && campus[node.x][node.y - 1] != 'X') {
            q.push(Node(node.x, node.y - 1));
        }
        
        if (node.y < m - 1 && campus[node.x][node.y + 1] != 'X') {
            q.push(Node(node.x, node.y + 1));
        }
    }
    
    if (score > 0) cout << score;
    else cout << "TT";
    
    return 0;
}
