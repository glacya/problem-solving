// BOJ 12851 - 숨바꼭질 2
// 난이도: Gold IV
// 푼 날짜: 2023-02-27
// https://www.acmicpc.net/problem/12851

#include <vector>
#include <iostream>
#include <algorithm>
#include <string>

using namespace std;

int main(void) {
    int N, K;
    
    cin >> N >> K;
    
    const int max_index = 100001;
    
    vector<int> search_time(max_index, 0x7fffffff);
    vector<int> ways(max_index);
    
    vector<int> node_to_visit;
    node_to_visit.push_back(N);
    
    int current_time = 0;
    bool searching = true;
    
    while (searching) {
        vector<int> next_to_visit;
        for (int node: node_to_visit) {
            if (node == K) searching = false;
            
            if (search_time[node] > current_time) {
                search_time[node] = current_time;
                ways[node] = 1;
                
                if (node > 0) {
                next_to_visit.push_back(node - 1);
                }
                if (node + 1 < max_index) {
                    next_to_visit.push_back(node + 1);
                }
                if (node * 2 < max_index) {
                    next_to_visit.push_back(node * 2);
                }
            }
            else if (search_time[node] == current_time) {
                ways[node]++;
                if (node > 0) {
                    next_to_visit.push_back(node - 1);
                }
                if (node + 1 < max_index) {
                    next_to_visit.push_back(node + 1);
                }
                if (node * 2 < max_index) {
                    next_to_visit.push_back(node * 2);
                }
            }
            
            
        }
        current_time++;
        node_to_visit = next_to_visit;
    }
    
    cout << current_time - 1 << endl << ways[K];
    
    return 0;
}
