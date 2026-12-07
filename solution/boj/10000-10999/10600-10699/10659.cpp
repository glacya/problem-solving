// BOJ 10659 - Dictionary
// 난이도: Gold III
// 푼 날짜: 2023-07-05
// https://www.acmicpc.net/problem/10659

#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    while (1) {
        int N;
        cin >> N;
        
        if (N == 0) break;
        
        vector<vector<bool>> order(26, vector<bool>(26, false));
        vector<int> in_deg(26);
        
        string prev;
        bool ans = true;
        for (int i = 0; i < N; i++) {
            string now;
            cin >> now;
            
            int s = 0;
            while (ans) {
                if (s >= prev.size() || s >= now.size()) {
                    if (now.size() < prev.size()) {
                        ans = false;
                    }
                    prev = now;
                    break;
                }
                
                if (prev[s] != now[s]) {
                    // cout << "Precedence " << (int) (prev[s] - 'a') << "->" << (int) (now[s] - 'a') << "\n";
                    int i1 = (int) (prev[s] - 'a');
                    int i2 = (int) (now[s] - 'a');
                    
                    if (!order[i1][i2]) {
                        order[i1][i2] = true;
                        in_deg[i2]++;
                    }
                    prev = now;
                    break;
                }
                s++;
            }
        }
        
        if (!ans) {
            cout << "no\n";
            continue;
        }
        
        queue<int> q;
        for (int i = 0; i < 26; i++) {
            if (in_deg[i] == 0) q.push(i);
        }
        
        for (int i = 0; i < 26; i++) {
            if (q.empty()) {
                ans = false;
                break;
            }
            
            int x = q.front();
            q.pop();
            for (int j = 0; j < 26; j++) {
                if (order[x][j]) {
                    // cout << x << " has child " << j << " of indegree " << in_deg[j] << "\n";
                    if (--in_deg[j] == 0) {
                        // cout << "  Pushed " << j << "\n";
                        q.push(j);
                    }
                }
            }
        }
        
        cout << (ans ? "yes" : "no") << "\n";
    }
    

    return 0;
}
