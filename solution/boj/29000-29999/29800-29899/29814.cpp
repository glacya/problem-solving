// BOJ 29814 - 원교수님 과제가 너무 많아요
// 난이도: Gold I
// 푼 날짜: 2023-10-23
// https://www.acmicpc.net/problem/29814

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Work {
public:
    int due;
    int t;
    int pts;
    
    Work() {}
    Work(int d, int t, int p) {
        this->due = d;
        this->t = t;
        this->pts = p;
    }
    
    bool operator<(const Work &w) const {
        return this->pts < w.pts;
    }
};

vector<int> parent;

int find(int v) {
    if (v == parent[v]) return v;
    else return parent[v] = find(parent[v]);
}

void unite(int v1, int v2) {
    int p1 = find(v1);
    int p2 = find(v2);
    
    if (p1 > p2) swap(p1, p2);
    
    parent[p2] = p1;
}

int main() {
    fastio;
    
    int n, c;
    cin >> n >> c;
    
    priority_queue<Work> pq;
    parent = vector<int>(n + 1);
    
    for (int i = 0; i <= n; i++) parent[i] = i;
    
    int max_points = 0;
    for (int i = 0; i < n; i++) {
        int d, t, p;
        cin >> d >> t >> p;
        
        max_points += p;
        pq.push(Work(d, t, p));
    }
    
    if (max_points < c) {
        cout << "I'm sorry professor Won!";
        return 0;
    }
    
    int bots = 0;
    int points_got = 0;
    
    while (points_got < c && !pq.empty()) {
        Work w = pq.top();
        pq.pop();
        
        int v = w.due - w.t + 1;
        int p = find(v);
        
        if (p > 0) {
            // cout << "Running bot on day " << p << ", earned " << w.pts << "\n";
            points_got += w.pts;
            bots++;
            unite(p - 1, p);
        }
    }
    
    if (points_got < c) {
        cout << "I'm sorry professor Won!";
    }
    else {
        cout << bots;
    }
}
