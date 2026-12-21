// BOJ 28092 - 우선순위와 쿼리
// 난이도: Gold I
// 푼 날짜: 2023-06-28
// https://www.acmicpc.net/problem/28092

#include <iostream>
#include <vector>
#include <set>

using namespace std;

struct comp {
    bool operator()(pair<int, int> p1, pair<int, int> p2) const {
        if (p1.second == p2.second) return p1.first > p2.first;
        return p1.second < p2.second;
    }  
};

vector<int> parent;
vector<int> min_elem;
vector<int> set_memo;
set<pair<int, int>, comp> set_size;

int find_parent(int index) {
    if (parent[index] == index) return index;
    return parent[index] = find_parent(parent[index]);
}

void union_parent(int i1, int i2) {
    int p1 = find_parent(i1);
    int p2 = find_parent(i2);
    
    if (p1 != p2) {
        parent[max(p1, p2)] = min(p1, p2);

        if (set_memo[p1] == 0 || set_memo[p2] == 0) {
            set_size.erase(make_pair(min(p1, p2), set_memo[min(p1, p2)]));
            set_memo[min(p1, p2)] = 0;
        }
        else {
            int mdex = min(p1, p2);
            set_size.erase(make_pair(mdex, set_memo[mdex]));
            set_memo[mdex] = set_memo[p1] + set_memo[p2];
            set_size.insert(make_pair(mdex, set_memo[mdex]));
        }

        set_size.erase(make_pair(max(p1, p2), set_memo[max(p1, p2)]));
        set_memo[max(p1, p2)] = 0;
        min_elem[p1] = min(min_elem[p1], min_elem[p2]);
        min_elem[p2] = min_elem[p1];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, Q;
    cin >> N >> Q;
    
    parent = vector<int>(N + 1);
    min_elem = vector<int>(N + 1);
    set_memo = vector<int>(N + 1, 1);
    
    for (int i = 1; i <= N; i++) {
        parent[i] = i;
        min_elem[i] = i;
        set_size.insert(make_pair(i, 1));
    }
    
    for (int i = 0; i < Q; i++) {
        int kind;
        cin >> kind;
        
        if (kind == 1) {
            int u, v;
            cin >> u >> v;
            
            if (find_parent(u) == find_parent(v)) {
                // cycle.
                int index = find_parent(u);
                set_size.erase(make_pair(index, set_memo[index]));
                set_memo[index] = 0;
            }
            else {
                union_parent(u, v);
            }
        }
        else {
            auto it = set_size.rbegin();
            int index = (*it).first;
            set_size.erase(make_pair(index, set_memo[index]));
            cout << min_elem[index] << "\n";
        }
    }
    return 0;
}
