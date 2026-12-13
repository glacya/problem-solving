// BOJ 14428 - 수열과 쿼리 16
// 난이도: Gold I
// 푼 날짜: 2023-04-15
// https://www.acmicpc.net/problem/14428

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

unsigned int element_start = 0;

void change_value(vector<unsigned int> &segtree, unsigned int index, unsigned int value) {
    // Be sure to accept index subtracted by 1 from the input.
    segtree[element_start + index] = value;
    
    unsigned int node_index = (element_start + index) / 2;
    if (segtree[node_index * 2] <= segtree[node_index * 2 + 1]) {
        segtree[node_index] = node_index * 2 - element_start;
    }
    else segtree[node_index] = node_index * 2 + 1 - element_start;
    
    node_index /= 2;
    
    while (node_index > 0) {
        if (segtree[element_start + segtree[node_index * 2]] <= segtree[element_start + segtree[node_index * 2 + 1]]) {
            segtree[node_index] = segtree[node_index * 2];
        }
        else segtree[node_index] = segtree[node_index * 2 + 1];
        
        node_index /= 2;
    }
    return;
}

pair<unsigned int, unsigned int> node_to_range(unsigned int node) {
    unsigned int offset = 0;
    unsigned int width = element_start;
    unsigned int level = node;
    
    while (level > 1) {
        level /= 2;
        width /= 2;
    }
    
    unsigned int step = width;
    while (node > 1) {
        if (node % 2) {
            offset += step;
        }
        node /= 2;
        step *= 2;
    }
    return make_pair(offset, offset + width - 1);
}

unsigned int find_minimum_index(vector<unsigned int> &segtree, unsigned int i1, unsigned int i2, unsigned int node) {
    if (i1 == i2) return i1;
    
    auto range = node_to_range(node);
    
    // cout << "find_minimum_index(" << i1 << ", " << i2 << ")\n";
    // cout << "node_to_range(" << node << ") = " << range.first << ", " << range.second << "\n";
    
    if (i1 == range.first && i2 == range.second) return segtree[node];
    
    unsigned int split_point = (range.first + range.second + 1) / 2;
    
    if (i1 >= split_point) return find_minimum_index(segtree, i1, i2, node * 2 + 1);
    
    if (i2 < split_point) return find_minimum_index(segtree, i1, i2, node * 2);
    
    unsigned int left_minimum_index = find_minimum_index(segtree, i1, split_point - 1, node * 2);
    unsigned int right_minimum_index = find_minimum_index(segtree, split_point, i2, node * 2 + 1);
    // cout << "left = " << left_minimum_index << ", right = " << right_minimum_index << "\n";
    if (segtree[element_start + left_minimum_index] <= segtree[element_start + right_minimum_index]) {
        return left_minimum_index;
    }
    else {
        return right_minimum_index;
    }
}

unsigned int upper_power_of_2(unsigned int integer) {
    unsigned int result = 1;
    while (result < integer) {
        result <<= 1;
    }
    return result * 2;
}

int main() {
    cin.tie(NULL);
    cout.tie(NULL);
    unsigned int N;
    cin >> N;
    
    unsigned int vector_size = upper_power_of_2(N);
    element_start = vector_size / 2;
    
    vector<unsigned int> segtree(vector_size + 1, -1u);

    for (unsigned int i = 0; i < N; i++) {
        unsigned int entry;
        cin >> entry;
        change_value(segtree, i, entry);
    }
    
    unsigned int M;
    cin >> M;
    for (unsigned int i = 0; i < M; i++) {
        unsigned int querykind, v1, v2;
        cin >> querykind >> v1 >> v2;
        
        if (querykind == 1) {
            change_value(segtree, v1 - 1, v2);
        }
        else {
            cout << find_minimum_index(segtree, v1 - 1, v2 - 1, 1) + 1 << "\n";
        }
    }
    
    return 0;
}
