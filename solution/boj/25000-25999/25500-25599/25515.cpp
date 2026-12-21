// BOJ 25515 - 트리 노드 합의 최댓값
// 난이도: Gold IV
// 푼 날짜: 2023-07-08
// https://www.acmicpc.net/problem/25515

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
typedef long long ll;

ll maximize(vector<vector<int>> &tree, vector<ll> &value, int index) {
    ll root_value = value[index];
    
    for (int x: tree[index]) {
        root_value += max(maximize(tree, value, x), 0ll);
    }
    return root_value;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n;
    cin >> n;
    
    vector<vector<int>> tree(n);
    vector<ll> value(n);
    
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        
        tree[a].push_back(b);
    }
    
    for (int i = 0; i < n; i++) {
        cin >> value[i];
    }
    
    cout << maximize(tree, value, 0);
    
    return 0;
}
