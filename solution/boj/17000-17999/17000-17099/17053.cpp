// BOJ 17053 - Konj
// 난이도: Gold II
// 푼 날짜: 2023-10-25
// https://www.acmicpc.net/problem/17053

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Segment {
public:
    pair<int, int> p1;
    pair<int, int> p2;
    bool vertical;
    int id;
    
    Segment() {}
    Segment(int id, pair<int, int> p1, pair<int, int> p2, bool v) {
        this->id = id;
        this->p1 = p1;
        this->p2 = p2;
        this->vertical = v;
    }
};



int main() {
    fastio;
    
    int n;
    cin >> n;
    
    map<pair<int, int>, vector<Segment>> segments;
    vector<bool> visited(n);
    
    int xmin = 1e9;
    int xmax = -1;
    int ymin = 1e9;
    int ymax = -1;
    
    vector<Segment> collected;
        
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        
        bool vertical = x1 == x2;
        
        Segment s1(i, {x1, y1}, {x2, y2}, vertical);
        Segment s2(i, {x2, y2}, {x1, y1}, vertical);
        
        segments[s1.p1].push_back(s1);
        segments[s2.p1].push_back(s2);
    }
    
    int x, y;
    cin >> x >> y;
    
    queue<pair<int, int>> q;
    
    for (auto &p: segments) {
        auto key = p.first;
        
        if (key.first == x) {
            for (Segment seg: p.second) {
                if (seg.vertical) {
                    if ((key.second <= y && y <= seg.p2.second) || (seg.p2.second <= y && y <= key.second)) {
                        q.push(seg.p1);
                        q.push(seg.p2);
                        collected.push_back(seg);
                        visited[seg.id] = true;
                    }
                }
            }
        }
        
        if (key.second == y) {
            for (Segment seg: p.second) {
                if (!seg.vertical) {
                    if ((key.first <= x && x <= seg.p2.first) || (seg.p2.first <= x && x <= key.first)) {
                        q.push(seg.p1);
                        q.push(seg.p2);
                        collected.push_back(seg);
                        visited[seg.id] = true;
                    }
                }
            }
        }
    }
    
    
    while (!q.empty()) {
        pair<int, int> v = q.front();
        q.pop();
        
        xmin = min(xmin, v.first);
        xmax = max(xmax, v.first);
        ymin = min(ymin, v.second);
        ymax = max(ymax, v.second);
        
        for (Segment x: segments[v]) {
            if (!visited[x.id]) {
                visited[x.id] = true;
                
                collected.push_back(x);
                q.push(x.p1 == v ? x.p2 : x.p1);
            }
        }
    }
    
    // cout << xmin << ", " << xmax << ", " << ymin << ", " << ymax << "\n";
    
    vector<string> answer(ymax - ymin + 1, string(xmax - xmin + 1, '.'));
    
    for (Segment s: collected) {
        pair<int, int> p1 = s.p1;
        pair<int, int> p2 = s.p2;
        
        if (p1 > p2) swap(p1, p2);
        
        for (int i = p1.first; i <= p2.first; i++) {
            for (int j = p1.second; j <= p2.second; j++) {
                answer[ymax - j][i - xmin] = '#';
            }
        }
    }
    
    for (string s: answer) {
        cout << s << "\n";
    }
}
