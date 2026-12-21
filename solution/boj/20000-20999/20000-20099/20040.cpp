// BOJ 20040 - 사이클 게임
// 난이도: Gold IV
// 푼 날짜: 2023-04-21
// https://www.acmicpc.net/problem/20040

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;
typedef long long ll;

int find_parent(vector<int> &parent, int index) {
    if (parent[index] == index) return index;
    else return parent[index] = find_parent(parent, parent[index]);
}

void union_parent(vector<int> &parent, int target, int new_friend) {
    int new_parent = find_parent(parent, new_friend);
    int old_parent = find_parent(parent, target);
    
    parent[old_parent] = new_parent;
    find_parent(parent, target);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int N, M;
    cin >> N >> M;
    
    vector<int> parent(N);
    
    for (int i = 0; i < N; i++) {
        parent[i] = i;
    }
    
    bool cycle = false;
    for (int i = 0; i < M; i++) {
        int v1, v2;
        cin >> v1 >> v2;
        int n1 = min(v1, v2);
        int n2 = max(v1, v2);
        
        if (find_parent(parent, n1) == find_parent(parent, n2)) {
            cout << i + 1;
            cycle = true;
            break;
        }
        
        union_parent(parent, n2, n1);
    }
    
    if (!cycle) cout << 0;
    
    return 0;
}
