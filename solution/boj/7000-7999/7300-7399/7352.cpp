// BOJ 7352 - Sorting all it out
// 난이도: Gold II
// 푼 날짜: 2023-10-12
// https://www.acmicpc.net/problem/7352

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int main() {
    fastio;
    
    while (1) {
        int n, m;
        cin >> n >> m;
        
        if (n == 0) break;
        
        vector<vector<int>> edges(n);
        vector<int> indeg(n);
        
        vector<pair<int, int>> edge_dex(m);
        for (int i = 0; i < m; i++) {
            string s;
            cin >> s;
            
            edge_dex[i] = make_pair(s[0] - 'A', s[2] - 'A');
        }
        
        bool found_sort = false;
        bool found_incons = false;
        string sequence;
        
        int i = 0;
        for (; i < m; i++) {
            pair<int, int> em = edge_dex[i];
            edges[em.first].push_back(em.second);
            indeg[em.second]++;
            
            vector<int> indeg_temp(indeg);
            queue<int> q;
            string seq;
            
            for (int j = 0; j < n; j++) {
                if (indeg_temp[j] == 0) {
                    q.push(j);
                }
            }
            
            bool undet = false;
            
            while (!q.empty()) {
                if (q.size() > 1) {
                    undet = true;
                }
                
                int v = q.front();
                q.pop();
                
                seq += (char) (v + 'A');
                
                for (int c: edges[v]) {
                    indeg_temp[c]--;
                    if (indeg_temp[c] == 0) {
                        q.push(c);
                    }
                    else if (indeg_temp[c] < 0) {
                        found_incons = true;
                        break;
                    }
                }
            }
            
            if (seq.size() != n) {
                found_incons = true;
                break;
            }
            else if (!undet) {
                sequence = seq;
                found_sort = true;
                break;
            }
        }
        
        i++;
        if (found_sort) {
            cout << "Sorted sequence determined after " << i << " relations: " << sequence << ".\n";
        }
        else if (found_incons) {
            cout << "Inconsistency found after " << i << " relations.\n";
        }
        else {
            cout << "Sorted sequence cannot be determined.\n";
        }
    }
}
