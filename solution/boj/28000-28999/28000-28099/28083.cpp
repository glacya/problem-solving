// BOJ 28083 - 마왕의 성
// 난이도: Platinum V
// 푼 날짜: 2023-09-03
// https://www.acmicpc.net/problem/28083

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

class Node {
public:
    int h;
    int index;
    
    Node() {}
    Node(int h, int index) {
        this->h = h;
        this->index = index;
    }
    
    bool operator<(const Node &n) const {
        return this->h < n.h;
    }
};

vector<Node> heights;
vector<int> parent;
vector<ll> set_sum;
vector<ll> result;
vector<ll> hn;

int find_parent(int v) {
    if (parent[v] == v) return v;
    else return parent[v] = find_parent(parent[v]);
}

void union_parent(int v1, int v2) {
    int p1 = find_parent(v1);
    int p2 = find_parent(v2);
    
    if (p1 == p2) return;
    if (p1 > p2) swap(p1, p2);
    
    parent[p1] = p2;
    set_sum[p2] = set_sum[p1] + set_sum[p2];
    set_sum[p1] = set_sum[p2];
    
    // cout << "\tunited " << v1 << " and " << v2 << ": " << set_sum[p2] << ", now belong in " << p2 << "\n";
}

int main() {
    fastio;
    
    int n, m;
    cin >> n >> m;
    
    parent = vector<int>(n * m);
    set_sum = vector<ll>(n * m);
    heights = vector<Node>(n * m);
    result = vector<ll>(n * m);
    hn = vector<ll>(n * m);
    
    for (int i = 0; i < n * m; i++) {
        int x;
        cin >> x;
        
        heights[i] = Node(x, i);
        hn[i] = x;
        parent[i] = i;
    }
    
    sort(heights.begin(), heights.end());
    
    for (int i = 0; i < n * m; i++) {
        cin >> set_sum[i];
    }
    
    int index = 0;
    while (index < n * m) {
        int si = index;
        int sh = heights[index].h;
        
        // cout << "Picking " << si << " with height of " << sh << "\n";
        
        while (index < n * m && heights[index].h == sh) {
            // cout << " Position: " << heights[index].index << "\n";
            index++;
        }
        
        for (int i = si; i < index; i++) {
            int pos = heights[i].index;
            
            if (pos / m < n - 1 && hn[pos + m] <= hn[pos]) {
                union_parent(pos, pos + m);
            }
            if (pos / m > 0 && hn[pos - m] <= hn[pos]) {
                union_parent(pos, pos - m);
            }
            if (pos % m < m - 1 && hn[pos + 1] <= hn[pos]) {
                union_parent(pos, pos + 1);
            }
            if (pos % m > 0 && hn[pos - 1] <= hn[pos]) {
                union_parent(pos, pos - 1);
            }
        }
        
        for (int i = si; i < index; i++) {
            int p = find_parent(heights[i].index);
            result[heights[i].index] = set_sum[p];
        }
    }
    
    for (int i = 0; i < n * m; i++) {
        cout << result[i] << " ";
        if (i % m == m - 1) cout << "\n";
    }
}
