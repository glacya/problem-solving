// BOJ 18436 - 수열과 쿼리 37
// 난이도: Gold I
// 푼 날짜: 2023-04-21
// https://www.acmicpc.net/problem/18436

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;
typedef pair<ll, ll> pll;

ll element_start = 0;

void change_value(vector<pll> &segtree, ll index, ll value) {
    // Be sure to accept index subtracted by 1 from the input.
    segtree[element_start + index] = make_pair(1 - value % 2, value % 2);
    
    ll rise_index = (element_start + index) / 2;
    while (rise_index > 0) {
        pll left = segtree[rise_index * 2];
        pll right = segtree[rise_index * 2 + 1];
        segtree[rise_index] = make_pair(left.first + right.first, left.second + right.second);
        rise_index /= 2;
    }
    return;
}

pair<ll, ll> node_to_range(ll node) {
    ll offset = 0;
    ll width = element_start;
    ll level = node;
    
    while (level > 1) {
        level /= 2;
        width /= 2;
    }
    
    ll step = width;
    while (node > 1) {
        if (node % 2) {
            offset += step;
        }
        node /= 2;
        step *= 2;
    }
    return make_pair(offset, offset + width - 1);
}

pll find_ans(vector<pll> &segtree, ll i1, ll i2, ll node) {
    if (i1 == i2) return segtree[element_start + i1];
    
    auto range = node_to_range(node);
    
    if (i1 == range.first && i2 == range.second) return segtree[node];
    
    ll split_point = (range.first + range.second + 1) / 2;
    
    if (i1 >= split_point) return find_ans(segtree, i1, i2, node * 2 + 1);
    
    if (i2 < split_point) return find_ans(segtree, i1, i2, node * 2);
    
    pll left_ans = find_ans(segtree, i1, split_point - 1, node * 2);
    pll right_ans = find_ans(segtree, split_point, i2, node * 2 + 1);
    
    return make_pair(left_ans.first + right_ans.first, left_ans.second + right_ans.second);
}

ll upper_power_of_2(ll integer) {
    ll result = 1;
    while (result < integer) {
        result <<= 1;
    }
    return result * 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    ll N, M;
    cin >> N;
    
    ll vector_size = upper_power_of_2(N);
    element_start = vector_size / 2;
    
    vector<pll> segtree(vector_size + 1, pll(0, 0));

    for (ll i = 0; i < N; i++) {
        ll entry;
        cin >> entry;
        change_value(segtree, i, entry);
    }
    
    cin >> M;
    for (int i = 0; i < M; i++) {
        ll kind, v1, v2;
        cin >> kind >> v1 >> v2;
        
        switch (kind) {
            case 1: {
                change_value(segtree, v1 - 1, v2);
                break;
            }
            case 2: {
                pll ans = find_ans(segtree, v1 - 1, v2 - 1, 1);
                cout << ans.first << "\n";
                break;   
            }
            case 3: {
                pll ans = find_ans(segtree, v1 - 1, v2 - 1, 1);
                cout << ans.second << "\n";
                break;   
            }
            default:
                break;
        }
    }
    
    return 0;
}
