// BOJ 4195 - 친구 네트워크
// 난이도: Gold II
// 푼 날짜: 2023-11-27
// https://www.acmicpc.net/problem/4195

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

vector<int> set_size;
vector<int> parent;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    if (p1 != p2) {
        parent[p2] = p1;
        set_size[p1] += set_size[p2];
    }
}

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        parent = vector<int>(n * 2);
        set_size = vector<int>(n * 2, 1);
        map<string, int> index;
        
        for (int i = 0; i < n * 2; i++) {
            parent[i] = i;
        }
        
        int si = 0;
        for (int i = 0; i < n; i++) {
            string s1, s2;
            cin >> s1 >> s2;
            
            if (index.find(s1) == index.end()) {
                index[s1] = si++;
            }
            
            if (index.find(s2) == index.end()) {
                index[s2] = si++;
            }
            
            int i1 = index[s1];
            int i2 = index[s2];
            
            unite(i1, i2);
            cout << set_size[find(i1)] << "\n";
        }
    }
}
