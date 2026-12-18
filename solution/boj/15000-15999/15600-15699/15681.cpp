// BOJ 15681 - 트리와 쿼리
// 난이도: Gold V
// 푼 날짜: 2023-07-17
// https://www.acmicpc.net/problem/15681

#include <iostream>
#include <vector>

using namespace std;

int traverse(vector<bool> &visited, vector<int> &size, vector<vector<int>> &edge, int vertex) {
   visited[vertex] = true;
   
   int subtree_size = 1;
   
   for (int child: edge[vertex]) {
       if (!visited[child]) {
           subtree_size += traverse(visited, size, edge, child);
       }
   }
   
   size[vertex] = subtree_size;
   return subtree_size;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, R, Q;
    cin >> N >> R >> Q;
    
    vector<bool> visited(N + 1);
    vector<int> size(N + 1);
    vector<vector<int>> edge(N + 1);
    
    for (int i = 1; i < N; i++) {
        int u, v;
        cin >> u >> v;
        
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    
    traverse(visited, size, edge, R);
    
    for (int i = 0; i < Q; i++) {
        int u;
        cin >> u;
        
        cout << size[u] << "\n";
    }

    return 0;
}
