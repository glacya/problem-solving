// BOJ 28424 - 의리 게임
// 난이도: Gold III
// 푼 날짜: 2023-08-19
// https://www.acmicpc.net/problem/28424

#include <bits/stdc++.h>

using namespace std;
typedef long long ll;

int find_parent(vector<int> &parent, int v) {
    if (parent[v] == v) {
        return v;
    }
    return parent[v] = find_parent(parent, parent[v]);
}

void union_parent(vector<int> &parent, int v1, int v2) {
    int p1 = find_parent(parent, v1);
    int p2 = find_parent(parent, v2);
    
    if (p1 != p2) {
        parent[p1] = p2;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int N, Q;
    cin >> N >> Q;
    
    vector<ll> drink_max(N + 1);
    vector<ll> drank(N + 1);
    
    vector<int> parent(N + 1);
    vector<pair<int, int>> interval(N + 1);
    
    for (int i = 1; i <= N; i++) {
        cin >> drink_max[i];
        parent[i] = i;
        interval[i] = make_pair(i, i);
    }
    
    while (Q--) {
        int qtype;
        cin >> qtype;
        
        if (qtype == 1) {
            int start;
            ll x;
            cin >> start >> x;
            
            int index = start;
            while (index <= N && x > 0) {
                // cout << "On person " << index << "\n";
                ll drink_now = min(x, drink_max[index] - drank[index]);
                
                int p = find_parent(parent, index);
                
                if (drink_now == 0) {
                    index = interval[p].second + 1;
                    continue;
                }
                
                x -= drink_now;
                drank[index] += drink_now;
                
                if (drank[index] == drink_max[index]) {
                    int left = index;
                    int right = index;
                    
                    if (drank[index - 1] == drink_max[index - 1]) {
                        int left_parent = find_parent(parent, index - 1);
                        left = interval[left_parent].first;
                        
                        union_parent(parent, index, index - 1);
                    }
                    
                    if (index < N && drank[index + 1] == drink_max[index + 1]) {
                        int right_parent = find_parent(parent, index + 1);
                        right = interval[right_parent].second;
                        
                        union_parent(parent, index, index + 1);
                    }
                    
                    p = find_parent(parent, index);
                    interval[p] = make_pair(left, right);
                }
                
                index = interval[p].second + 1;
            }
        }
        else {
            int i;
            cin >> i;
            
            cout << drank[i] << "\n";
        }
    }

    return 0;
}
