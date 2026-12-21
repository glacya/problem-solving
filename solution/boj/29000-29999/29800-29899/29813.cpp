// BOJ 29813 - 최애의 팀원
// 난이도: Silver III
// 푼 날짜: 2023-09-15
// https://www.acmicpc.net/problem/29813

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

constexpr ll mod = 1e9;

int main() {
    int n;
    cin >> n;
    
    vector<bool> marked(n);
    vector<string> init(n);
    vector<int> code(n);
    
    for (int i = 0; i < n; i++) {
        cin >> init[i] >> code[i];
    }
    
    int cnt = n / 2;
    int i = 0;
    while (cnt) {
        while (marked[i]) {
            i = (i + 1) % n;
        }
        
        marked[i] = true;
        // cout << "Student " << i << " finds ";
        int step = code[i] - 1;
        while (1) {
            if (!marked[i]) {
                step--;
            }
            i = (i + 1) % n;
            
            if (!marked[i] && step == 0) break;
        }
        marked[i] = true;
        // cout << " student " << i << "\n";
        cnt--;
    }
    
    for (int i = 0; i < n; i++) {
        if (!marked[i]) {
            cout << init[i];
            break;
        }
    }
}
