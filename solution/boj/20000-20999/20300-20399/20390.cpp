// BOJ 20390 - 완전그래프의 최소 스패닝 트리
// 난이도: Gold I
// 푼 날짜: 2023-08-12
// https://www.acmicpc.net/problem/20390

#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef long long ll;
typedef __int128 bll;

class Edge {
public:
    int dest = -1;
    ll weight = 0;
    
    Edge() {}
    Edge(int d, ll w) {
        this->dest = d;
        this->weight = w;
    }
    
    bool operator<(const Edge &e) const {
        return this->weight > e.weight;
    }
};

ll get_dist(vector<ll> &x, ll x1, ll x2, ll A, ll B, ll C, ll D) {
    if (x1 > x2) swap(x1, x2);
    
    bll bx1 = (bll) x[x1];
    bll bx2 = (bll) x[x2];
    bll bA = (bll) A;
    bll bB = (bll) B;
    bll bC = (bll) C;
    
    bll mid = (bx1 * bA + bx2 * bB) % bC;
    
    return ((ll) mid) ^ D;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N;
    ll A, B, C, D;
    cin >> N >> A >> B >> C >> D;
    
    vector<ll> x(N);
    
    for (int i = 0; i < N; i++) {
        cin >> x[i];
    }
    
    vector<bool> in_set(N);
    vector<ll> dist(N);
    in_set[0] = true;
    
    for (int i = 1; i < N; i++) {
        dist[i] = get_dist(x, 0, i, A, B, C, D);
    }
    
    ll mst_sum = 0;
    int prev_vertex = 0;
    for (int i = 1; i < N; i++) {
        int next_vertex = -1;
        ll local_min = 1e14;
        for (int j = 0; j < N; j++) {
            if (!in_set[j]) {
                ll w = get_dist(x, prev_vertex, j, A, B, C, D);
                
                if (w < dist[j]) {
                    dist[j] = w;
                }
                
                if (dist[j] < local_min) {
                    next_vertex = j;
                    local_min = dist[j];
                }
            }
        }
        
        mst_sum += local_min;
        prev_vertex = next_vertex;
        in_set[next_vertex] = true;
    }
    
    cout << mst_sum;

    return 0;
}
