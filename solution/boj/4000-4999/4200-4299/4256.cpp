// BOJ 4256 - 트리
// 난이도: Gold II
// 푼 날짜: 2023-10-15
// https://www.acmicpc.net/problem/4256

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> pre;
vector<int> in;
int px = 0;

void postorder(int v, int left, int right) {
    // cout << "postorder(" << left << ", " << right << ")\n";
    for (int i = left; i < right; i++) {
        if (in[i] == v) {
            px++;
            postorder(pre[px], left, i);
            postorder(pre[px], i + 1, right);
            
            cout << v << " ";
            break;
        }
    }
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        pre = vector<int>(n);
        in = vector<int>(n);
        px = 0;
        
        for (int i = 0; i < n; i++) cin >> pre[i];
        for (int i = 0; i < n; i++) cin >> in[i];
        
        postorder(pre[0], 0, n);
        
        cout << "\n";
    }
}
