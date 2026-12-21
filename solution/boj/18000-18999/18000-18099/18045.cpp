// BOJ 18045 - Frogs
// 난이도: Gold II
// 푼 날짜: 2023-10-19
// https://www.acmicpc.net/problem/18045

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;
typedef __int128 xll;

class Frog {
public:
    int skill;
    int left;
    int right;
    
    Frog() {}
    Frog(int s, int l, int r) {
        this->skill = s;
        this->left = l;
        this->right = r;
    }
    
    bool operator<(const Frog &f) const {
        return this->skill < f.skill;
    }
};

int main() {
    fastio;
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        vector<Frog> frogs(n);
        
        for (int i = 0; i < n; i++) {
            int r, s;
            cin >> r >> s;
            
            frogs[i] = Frog(s, i + 1 - r, i + 1 + r);
        }
        
        auto cmp = [](const Frog &f1, const Frog &f2) -> bool { return f1.left < f2.left; };
        sort(frogs.begin(), frogs.end(), cmp);
        
        priority_queue<Frog> pq;
        int si = 0;
        int fi = 0;
        int max_team = 0;
        while (fi < n && si < n) {
            while (fi < n && frogs[fi].left <= si) {
                pq.push(frogs[fi]);
                fi++;
            }
            
            int value = 0;
            queue<Frog> q;
            while (q.size() < 3 && !pq.empty()) {
                Frog fr = pq.top();
                
                if (fr.right >= si) {
                    q.push(fr);
                    value += fr.skill;
                }
                
                pq.pop();
            }
            
            if (q.size() == 3) {
                max_team = max(max_team, value);
            }
            
            while (!q.empty()) {
                pq.push(q.front());
                q.pop();
            }
            
            si++;
        }
        
        cout << max_team << "\n";
    }
}
