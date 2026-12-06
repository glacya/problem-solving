// BOJ 2653 - 안정된 집단
// 난이도: Gold IV
// 푼 날짜: 2023-05-31
// https://www.acmicpc.net/problem/2653

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

bool compare_group(vector<int> &g1, vector<int> &g2) {
    return g1[0] < g2[0];
}


int main()
{
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    // cout.tie(0);
    
    int n;
    cin >> n;
    
    vector<vector<bool>> edge(n, vector<bool>(n));
    
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x;
            cin >> x;
            edge[i][j] = (bool) x;
        }
    }

    int collected = 0;
    vector<bool> visited(n, false);
    vector<vector<int>> groups;
    
    bool unstable = false;
    while (collected < n) {
        queue<int> q;
        vector<int> group;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                q.push(i);
                visited[i] = true;
                break;
            }
        }
        
        while (!q.empty()) {
            int current = q.front();
            q.pop();
            group.push_back(current);
            
            for (int i = 0; i < n; i++) {
                if (!edge[current][i] && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
        
        if (group.size() == 1) {
            unstable = true;
            break;
        }
        
        sort(group.begin(), group.end());
        groups.push_back(group);
        collected += group.size();
    }
    
    if (unstable) {
        cout << 0;
    }
    else {
        sort(groups.begin(), groups.end(), compare_group);
        cout << groups.size() << "\n";
        for (auto g: groups) {
            for (auto x: g) {
                cout << x + 1 << " ";
            }
            cout << "\n";
        }
    }

    
    return 0;
}
