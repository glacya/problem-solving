// BOJ 30054 - 웨이팅
// 난이도: Gold III
// 푼 날짜: 2023-09-23
// https://www.acmicpc.net/problem/30054

#include <bits/stdc++.h>

#define fastio ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

using namespace std;
typedef long long ll;

class Res {
public:
    int reserve;
    int arrive;
    
    Res() {}
    Res(int r, int a) {
        this->reserve = r;
        this->arrive = a;
    }
};

bool cmpa(const Res &r1, const Res &r2) {
    if (r1.arrive == r2.arrive) return r1.reserve < r2.reserve;
    return r1.arrive < r2.arrive;
}

int main() {
    fastio;
    
    int n;
    cin >> n;
    
    vector<Res> res(n);
    
    for (int i = 0; i < n; i++) {
        int r, a;
        cin >> r >> a;
        
        res[i] = Res(r, a);
    }
    
    sort(res.begin(), res.end(), cmpa);
    
    queue<Res *> q;
    vector<int> processed(200001);
    vector<bool> out_queue(200001);
    
    int t = res[0].arrive;
    int index = 0;
    int max_wait = 0;
    while (index < n || !q.empty()) {
        while (index < n && res[index].arrive == t) {
            if (res[index].reserve >= t) {
                processed[res[index].reserve] = t;
            }
            Res *r = new Res(res[index]);
            q.push(r);
            
            index++;
        }
        
        if (t <= 200000 && processed[t] > 0 && !out_queue[t]) {
            max_wait = max(max_wait, t - processed[t]);
            out_queue[t] = true;
        }
        else {
            while (!q.empty() && out_queue[q.front()->reserve]) {
                q.pop();
            }
            
            if (!q.empty()) {
                Res *rt = q.front();
                out_queue[rt->reserve] = true;
                max_wait = max(max_wait, t - rt->arrive);
                q.pop();
            }
        }
        t++;
    }
    
    cout << max_wait;
    return 0;
}
