// BOJ 30686 - 과제 제출하기
// 난이도: Gold V
// 푼 날짜: 2023-11-19
// https://www.acmicpc.net/problem/30686

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

int backtrack(vector<int> &d, vector<vector<int>> &kn, vector<int> &learned, int bm, int step, int learn_count) {
    int n = d.size();
    int m = kn.size();
    
    if (bm == ((1 << m) - 1)) {
        // cout << "Returning " << learn_count << "\n";
        return learn_count;
    }
    
    int min_val = 1e9;
    for (int i = 0; i < m; i++) {
        if (!(bm & (1 << i))) {
            // cout << "Working on problem " << i << "\n";
            int nbm = bm | (1 << i);
            
            vector<int> next_learned(learned);
            int lc = learn_count;
            for (int j: kn[i]) {
                j--;
                if (next_learned[j] <= step) {
                    // cout << "Setting nl to " << step + d[j] << "\n";
                    next_learned[j] = step + d[j];
                    lc++;
                }
            }
            
            min_val = min(min_val, backtrack(d, kn, next_learned, nbm, step + 1, lc));
        }
    }
    
    return min_val;
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    vector<int> d(n);
    vector<vector<int>> kn(m);
    
    for (int i = 0; i < n; i++) {
        cin >> d[i];
    }
    
    for (int i = 0; i < m; i++) {
        int k;
        cin >> k;
        
        vector<int> v(k);
        
        for (int j = 0; j < k; j++) {
            cin >> v[j];
        }
        
        kn[i] = v;
    }
    
    vector<int> learned(n, -200);
    
    cout << backtrack(d, kn, learned, 0, 0, 0);
}
