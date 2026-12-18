// BOJ 14940 - 쉬운 최단거리
// 난이도: Silver I
// 푼 날짜: 2023-06-07
// https://www.acmicpc.net/problem/14940

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Node {
public:
    int x;
    int y;
    int dist;
    
    Node(){}
    Node(int x, int y, int d) {
        this->x = x;
        this->y = y;
        this->dist = d;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<vector<int>> distance(n, vector<int>(m, -1));
    Node start;
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int x;
            cin >> x;
            
            if (x == 2) {
                start = Node(i, j, 0);
                distance[i][j] = 0;
            }
            if (x == 0) distance[i][j] = 0;
        }
    }
    
    queue<Node> q;
    q.push(start);
    
    while (!q.empty()) {
        Node node = q.front();
        q.pop();
        
        int x = node.x;
        int y = node.y;
        int dist = node.dist;
        
        if (x > 0 && distance[x - 1][y] < 0) {
            distance[x - 1][y] = dist + 1;
            q.push(Node(x - 1, y, dist + 1));
        }
        
        if (x < n - 1 && distance[x + 1][y] < 0) {
            distance[x + 1][y] = dist + 1;
            q.push(Node(x + 1, y, dist + 1));
        }
        
        if (y > 0 && distance[x][y - 1] < 0) {
            distance[x][y - 1] = dist + 1;
            q.push(Node(x, y - 1, dist + 1));
        }
        
        if (y < m - 1 && distance[x][y + 1] < 0) {
            distance[x][y + 1] = dist + 1;
            q.push(Node(x, y + 1, dist + 1));
        }
    }
    
    for (auto v: distance) {
        for (auto x: v) {
            cout << x << " ";
        }
        cout << "\n";
    }

    return 0;
}
