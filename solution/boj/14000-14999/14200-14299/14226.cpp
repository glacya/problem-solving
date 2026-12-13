// BOJ 14226 - 이모티콘
// 난이도: Gold IV
// 푼 날짜: 2023-05-31
// https://www.acmicpc.net/problem/14226

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

class Node {
    public:
    int icons = 0;
    int time = 0;
    
    Node(){}
    Node(int i, int t) {
        this->icons = i;
        this->time = t;
    }
    
    bool operator<(const Node n) const {
        return this->time > n.time;
    }
};

int main()
{
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    // cout.tie(0);
    
    int S;
    cin >> S;
    
    priority_queue<Node> q;
    q.push(Node(1, 0));
    
    vector<int> visited(2 * S, 1e9);

    while (1) {
        Node node = q.top();
        q.pop();
        // cout << node.icons << " " << node.time << "\n";
        visited[node.icons] = min(visited[node.icons], node.time);
        if (node.icons == S) {
            break;
        }
        
        // Copy current icons to clipboard
        if (node.icons > 0) {
            for (int i = 1; (i + 1) * node.icons < 2 * S; i++) {
                int index = (i + 1) * node.icons;
                if (visited[index] > node.time + 1 + i) {
                    q.push(Node(index, node.time + 1 + i));
                }
            }
        }
        
        
        if (node.icons > 1 && visited[node.icons - 1] > node.time + 1) {
            q.push(Node(node.icons - 1, node.time + 1));
        }
    }
    
    cout << visited[S];
    
    return 0;
}
