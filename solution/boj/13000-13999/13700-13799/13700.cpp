// BOJ 13700 - 완전 범죄
// 난이도: Silver I
// 푼 날짜: 2023-05-31
// https://www.acmicpc.net/problem/13700

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

class Node {
    public:
    int pos = 0;
    int time = 0;
    
    Node(){}
    Node(int p, int t) {
        this->pos = p;
        this->time = t;
    }
};

int main()
{
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    // cout.tie(0);
    
    int n, start, dest, f, b, k;
    cin >> n >> start >> dest >> f >> b >> k;
    
    vector<bool> police(n + 1, false);
    vector<int> mapo(n + 1, 1e9);
    
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        police[x] = true;
    }

    int min_time = -1;
    queue<Node> q;
    q.push(Node(start, 0));
    
    while (!q.empty()) {
        Node node = q.front();
        q.pop();
        // cout << node.pos << " " << node.time << "\n";
        
        if (node.pos == dest) {
            min_time = node.time;
            break;
        }
        
        if (node.time >= mapo[node.pos]) continue;
        if (police[node.pos]) continue;
        
        mapo[node.pos] = node.time;
        
        if (node.pos + f <= n) {
            q.push(Node(node.pos + f, node.time + 1));
        }
        
        if (node.pos - b > 0) {
            q.push(Node(node.pos - b, node.time + 1));
        } 
    }
    
    if (min_time < 0) {
        cout << "BUG FOUND";
    }
    else {
        cout << min_time;
    }
    
    return 0;
}
